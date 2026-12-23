"""region_layout.py ID --base REV [--apply] : brings the EU layout changes made since REV to a region version.

When the EU project (root) merges / splits / renames functions, corrects references or adds link symbols, the EU files
no longer fit the functions of versions/<ID>. Functions of both versions are paired in order (same size, same code once
addresses are masked), which gives the address of each EU function here; then, for what changed in the EU since REV:
  symbols.txt      functions and labels of the changed ranges, names built on an address follow the address
  relocs.txt       the changed references; the target is read from this version's ROM, never computed from the EU
  lcf_symbols.txt, inline_data.txt, asm_allowed.txt, include/globals.h   same lines with this version's addresses
Sources of a symbol that disappears or changes size are removed, sources of a renamed one are renamed. Without --apply: only shows.
"""
import argparse
import difflib
import re
import struct
import subprocess
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
SYM = re.compile(r'^(\S+) kind:(\w+)(\([^)]*\))? addr:0x([0-9a-f]+)(.*)$')
REL = re.compile(r'^from:0x([0-9a-f]+) kind:(\w+) to:0x([0-9a-f]+)(?: add:(-?0x[0-9a-f]+))?(.*)$')
ADDR = re.compile(r'(?<![0-9a-f])(0[12][0-9a-f]{6})(?![0-9a-f])')


def old(rev, path):
    return subprocess.run(['git', 'show', f'{rev}:{path}'], cwd=ROOT, capture_output=True, text=True).stdout


def symbols(text):
    out = []
    for line in text.splitlines():
        m = SYM.match(line)
        if m:
            size = re.search(r'size=0x([0-9a-f]+)', m[3] or '')
            out.append((int(m[4], 16), m[1], m[2], int(size[1], 16) if size else 0, 'thumb' in (m[3] or ''), line))
    return sorted(out, key=lambda x: x[0])


class Image:
    def __init__(self, extract, name):
        if name.startswith('ov'):
            meta = (extract / 'arm9_overlays' / 'overlays.yaml').read_text()
            self.base = int(re.search(rf'- id: {int(name[2:])}\s+base_address: (\d+)', meta)[1])
            self.b = (extract / 'arm9_overlays' / f'{name}.bin').read_bytes()
            return
        meta = (extract / 'arm9' / f'{name}.yaml').read_text()
        self.base = int(re.search(r'base_address: (\d+)', meta)[1])
        self.b = (extract / 'arm9' / f'{name}.bin').read_bytes()

    def word(self, a):
        return struct.unpack_from('<I', self.b, a - self.base)[0]

    def mask(self, a, n, thumb):
        """Code with branch targets and addresses hidden."""
        c = self.b[a - self.base:a - self.base + n]
        if thumb:
            return tuple(h if h >> 12 < 14 else h >> 12 for h, in struct.iter_unpack('<H', c[:len(c) & ~1]))
        return tuple(w >> 24 if w >> 25 & 7 == 5 else 'p' if 0x01ff8000 <= w < 0x02800000 else w
                     for w, in struct.iter_unpack('<I', c[:len(c) & ~3]))


def pairing(eu, here, ei, hi):
    ef = [s for s in eu if s[2] == 'function' and s[3]]
    hf = [s for s in here if s[2] == 'function' and s[3]]
    ek = [(s[3], hash(ei.mask(s[0], s[3], s[4]))) for s in ef]
    hk = [(s[3], hash(hi.mask(s[0], s[3], s[4]))) for s in hf]
    out = []
    for op, a, b, c, d in difflib.SequenceMatcher(None, ek, hk, False).get_opcodes():
        if op == 'equal':
            out += zip(ef[a:b], hf[c:d])
        elif op == 'replace':  # same code with other constants: pair by size, in order
            sm = difflib.SequenceMatcher(None, [k[0] for k in ek[a:b]], [k[0] for k in hk[c:d]], False)
            for x, y, n in sm.get_matching_blocks():
                out += zip(ef[a + x:a + x + n], hf[c + y:c + y + n])
    return sorted(((e[0], e[3], h[0]) for e, h in out))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('id')
    ap.add_argument('--base', required=True)
    ap.add_argument('--apply', action='store_true')
    a = ap.parse_args()
    home = HERE / a.id
    ver = next(p.name for p in (home / 'config').iterdir() if (p / 'arm9').is_dir())
    cfg, ecfg = home / 'config' / ver / 'arm9', ROOT / 'config' / 'eu' / 'arm9'
    pairs, images, writes, notes = {}, {}, {}, []
    gone, renamed = [], {}

    def locate(mod, addr):
        """This version's address of an EU code address, None when unsure."""
        ps = pairs[mod]
        for e, n, h in ps:
            if e <= addr < e + max(n, 1):
                return h + addr - e
        before = [p for p in ps if p[0] + p[1] <= addr]
        after = [p for p in ps if p[0] > addr]
        if before and after:  # between two paired functions that moved by the same distance
            d1, d2 = before[-1][2] - before[-1][0], after[0][2] - after[0][0]
            if d1 == d2:
                return addr + d1
        elif before and mod.startswith('ov'):  # data after the last function of an overlay
            return addr + before[-1][2] - before[-1][0]
        return None

    moved = {}

    def locate_data(addr):
        """Address of an EU data address: the references of paired functions give known points; between two that moved
        by the same distance, everything did."""
        if not moved:
            for mod, sub in subs:
                for line in (ecfg / f'{sub}relocs.txt').read_text().splitlines():
                    m = REL.match(line)
                    if m and m[2] == 'load' and (h := locate(mod, int(m[1], 16))) and 0 <= h - images[mod][1].base <= len(images[mod][1].b) - 4:
                        f = int(m[1], 16)
                        if 0 <= f - images[mod][0].base <= len(images[mod][0].b) - 4:
                            e, w = images[mod][0].word(f), images[mod][1].word(h)
                            if 0x02000000 <= w < 0x02800000:
                                moved.setdefault(e, []).append(w - e)
        near = lambda k: max(set(moved[k]), key=moved[k].count)
        if addr in moved:
            return addr + near(addr)
        lo, hi_ = max((k for k in moved if k < addr), default=None), min((k for k in moved if k > addr), default=None)
        return addr + near(lo) if lo and hi_ and near(lo) == near(hi_) else None

    ovs = sorted(p.name for p in (ecfg / 'overlays').iterdir())
    for mod, sub, img in [('main', '', 'arm9'), ('itcm', 'itcm/', 'itcm')] + [(o, f'overlays/{o}/', o) for o in ovs]:
        ei, hi = Image(ROOT / 'extract' / 'eu', img), Image(home / 'extract' / ver, img)
        images[mod] = (ei, hi)
        path = f'config/eu/arm9/{sub}symbols.txt'
        was, now = symbols(old(a.base, path)), symbols((ecfg / f'{sub}symbols.txt').read_text())
        text = (cfg / f'{sub}symbols.txt').read_text()
        here = symbols(text)
        pairs[mod] = pairing(was, here, ei, hi)
        if not sub.startswith('ov'):
            notes.append(f'{mod}: {len(pairs[mod])} functions paired')
        a_lines, b_lines = {s[5] for s in was}, {s[5] for s in now}
        changed = {s[0] for s in was + now if (s[5] in a_lines) != (s[5] in b_lines) and s[2] in ('function', 'label')}
        lines = text.splitlines()
        byaddr = {}
        for s in here:
            byaddr.setdefault(s[0], []).append(s)
        for addr in sorted(changed):
            h = locate(mod, addr)
            if h is None:
                notes.append(f'  ? {addr:08x} not located')
                continue
            new = [s for s in now if s[0] == addr and s[2] in ('function', 'label')]
            cur = [s for s in byaddr.get(h, []) if s[2] in ('function', 'label')]
            if new and new[0][3] and new[0][2] == 'function':
                x, y = ei.mask(addr, new[0][3], new[0][4]), hi.mask(h, new[0][3], new[0][4])
                same = sum(p == q for p, q in zip(x, y)) / max(len(x), 1)
                if same < 0.9:
                    notes.append(f'  ? {addr:08x} -> {h:08x}: only {same:.0%} of the code is the same, left alone')
                    continue
            add = [s[5].replace(f'{addr:08x}', f'{h:08x}') for s in new]
            for s in cur:
                if s[5] in lines:
                    lines.remove(s[5])
            pos = next((i for i, l in enumerate(lines) if (m := SYM.match(l)) and int(m[4], 16) > h), len(lines))
            lines[pos:pos] = add
            o, n = [s[1] for s in cur if s[2] == 'function'], [s.split()[0] for s in add]
            if o and (not n or 'kind:function' not in add[0]):
                gone.append(o[0])
            elif o and cur[0][3] != new[0][3]:  # other size: its source, if any, is ported again
                gone.append(o[0])
            elif o and o[0] != n[0]:
                renamed[o[0]] = n[0]
            notes.append(f'  {addr:08x} -> {h:08x}: {[s[1] for s in cur]} -> {add}')
        # a function this version's dsd cut elsewhere, now inside a merged one
        funcs = [s for s in symbols('\n'.join(lines)) if s[2] == 'function']
        for s in funcs:
            if s[5] not in text and (inside := [t for t in funcs if s[0] < t[0] < s[0] + s[3]]):
                notes.append(f'  inside {s[1]}: {[t[1] for t in inside]} removed')
                lines = [x for x in lines if x not in {t[5] for t in inside}]
                gone += [t[1] for t in inside]
        writes[cfg / f'{sub}symbols.txt'] = '\n'.join(lines) + '\n'

    def target(mod, kind, f):
        w = images[mod][1]
        if kind.startswith('thumb_call'):
            x, y = struct.unpack_from('<HH', w.b, f - w.base)
            off = ((x & 0x7ff) << 12 | (y & 0x7ff) << 1)
            t = f + 4 + (off - (1 << 23) if off & 1 << 22 else off)
            return t & ~3 if kind.endswith('_arm') else t
        v = w.word(f)
        if kind == 'load':
            return v
        return f + 8 + (((v & 0xffffff) ^ 0x800000) - 0x800000) * 4

    subs = [('main', ''), ('itcm', 'itcm/')] + [(o, f'overlays/{o}/') for o in ovs]
    for mod, sub in subs:
        path = f'config/eu/arm9/{sub}relocs.txt'
        was = {l for l in old(a.base, path).splitlines() if REL.match(l)}
        now = {l for l in (ecfg / f'{sub}relocs.txt').read_text().splitlines() if REL.match(l)}
        file = cfg / f'{sub}relocs.txt'
        cur = {int(REL.match(l)[1], 16): l for l in file.read_text().splitlines() if REL.match(l)}
        n = {'set': 0, 'removed': 0, 'lost': 0}
        ei, hi = images[mod]
        new = {int(REL.match(l)[1], 16): REL.match(l) for l in now - was}
        for l in was - now:
            f = int(REL.match(l)[1], 16)
            h = locate(mod, f)
            if f not in new and h in cur:
                del cur[h]
                n['removed'] += 1
        # tables of addresses in .data / .rodata: found by the module that moved as a whole
        for f, m in new.items():
            h = locate(mod, f)
            if h is None:
                n['lost'] += 1
                continue
            plus = int(m[4], 16) if m[4] else 0
            t = target(mod, m[2], h)
            if not 0x01ff8000 <= t < 0x02800000:
                n['lost'] += 1
                continue
            cur[h] = f'from:0x{h:08x} kind:{m[2]} to:0x{t - plus:08x}' + (f' add:0x{plus:x}' if plus else '') + m[5]
            n['set'] += 1
        if not any(n.values()):
            continue
        notes.append(f'{mod} relocs: {n}')
        writes[file] = '\n'.join(cur[k] for k in sorted(cur)) + '\n'

    def translate(line, unsure):
        def one(m):
            v = int(m[1], 16)
            h = locate_data(v) if v >= 0x02116000 else locate('itcm' if v < 0x02000000 else 'main', v)
            if h is None:
                unsure.append(m[1])
                return m[1]
            return f'{h:08x}'
        return ADDR.sub(one, line)

    defined = {l.split()[0] for f in cfg.rglob('symbols.txt') for l in writes.get(f, f.read_text()).splitlines()
               if ' kind:' in l and 'kind:label' not in l}  # link symbols this version already has as data
    for name in ('lcf_symbols.txt', 'inline_data.txt'):
        out = []
        for line in (ecfg / name).read_text().splitlines():
            bad = []
            t = translate(line, bad)
            if bad and not line.startswith('#') and not all(b.startswith('027') for b in bad):
                notes.append(f'  {name}: skipped {line}')
                continue
            if t.split(' ')[0] not in defined:
                out.append(t)
        writes[cfg / name] = '\n'.join(out) + '\n'
    out, lost = [], 0
    for line in (ROOT / 'include/globals.h').read_text(encoding='utf-8').splitlines():
        bad = []
        t = translate(line, bad)
        if bad:
            lost += 1
            continue
        out.append(t)
    notes.append(f'globals.h: {len(out)} lines, {lost} globals not located')
    writes[home / 'include/globals.h'] = '\n'.join(out) + '\n'
    out = []
    for line in (ROOT / 'config/asm_allowed.txt').read_text(encoding='utf-8').splitlines():
        bad = []
        name = line.split()[0] if line and not line.startswith('#') else ''
        t = translate(line, bad)
        if name and any(b in name for b in bad):
            notes.append(f'  asm_allowed: skipped {name}')
            continue
        out.append(t)
    writes[home / 'config/asm_allowed.txt'] = '\n'.join(out) + '\n'

    # sources of the functions that went away or changed name
    dl_files = [cfg / 'delinks.txt', cfg / 'itcm/delinks.txt']
    comp = cfg.parent / 'compilers.txt'
    moves = []
    text = {f: f.read_text() for f in [*dl_files, comp]}
    for f in sorted((home / 'src').rglob('*.c*')):
        if f.stem in gone:
            rel = f.relative_to(home).as_posix()
            moves.append((f, None))
            for d in dl_files:
                text[d] = re.sub(rf'^{re.escape(rel)}:\n(?:[ \t]+.*\n)+\n?', '', text[d], flags=re.M)
            text[comp] = re.sub(rf'^{re.escape(rel)} .*\n', '', text[comp], flags=re.M)
        elif f.stem in renamed:
            rel, new = f.relative_to(home).as_posix(), f.with_name(renamed[f.stem] + f.suffix)
            moves.append((f, new))
            for d in text:
                text[d] = text[d].replace(rel, new.relative_to(home).as_posix())
    writes.update(text)
    notes += [f'gone {gone}', f'renamed {renamed}', f'files {[(m[0].name, m[1] and m[1].name) for m in moves]}']
    edits = {}
    if renamed:
        rx = re.compile(r'\b(' + '|'.join(map(re.escape, renamed)) + r')\b')
        for f in [*(home / 'src').rglob('*.c*'), *(home / 'include').rglob('*.h')]:
            s = f.read_text(encoding='utf-8')
            if rx.search(s):
                edits[f] = rx.sub(lambda m: renamed[m[1]], s)
    notes.append(f'{len(edits)} sources use a renamed symbol')
    print('\n'.join(notes))
    if a.apply:
        for f, s in {**writes, **edits}.items():
            f.write_text(s, encoding='utf-8', newline='\n')
        for f, new in moves:
            f.unlink() if new is None else f.rename(new)
        print('written')


if __name__ == '__main__':
    main()
