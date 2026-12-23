"""region_twins.py ID OUT : EU source of every function still unmatched in versions/<ID>, renamed for this version.

Pairs like region_layout.py, then the functions left between two paired neighbours by position when both versions have
as many of them (a function whose size changed with a struct offset has no twin by size or by code). Every symbol is
translated by address, not by name. Writes OUT/NAME.c|.cpp + OUT/miss.json (input of prototypes/immfix.py, litshift.py).
"""
import json
import re
import sys
from pathlib import Path

import region_layout as rl

ROOT, HERE = rl.ROOT, rl.HERE
home, out = HERE / sys.argv[1], Path(sys.argv[2])
ver = next(p.name for p in (home / 'config').iterdir() if (p / 'arm9').is_dir())
cfg, ecfg = home / 'config' / ver / 'arm9', ROOT / 'config/eu/arm9'
mods = [('main', '', 'arm9'), ('itcm', 'itcm/', 'itcm')] + [(p.name, f'overlays/{p.name}/', p.name)
                                                          for p in sorted((ecfg / 'overlays').iterdir())]
fmap, votes, ename, hname, gaps = {}, {}, {}, {}, []
for mod, sub, img in mods:
    ei, hi = rl.Image(ROOT / 'extract/eu', img), rl.Image(home / 'extract' / ver, img)
    eu, here = rl.symbols((ecfg / f'{sub}symbols.txt').read_text()), rl.symbols((cfg / f'{sub}symbols.txt').read_text())
    for s in eu:
        ename.setdefault(s[1], (mod, s[0]))
    for s in here:
        if s[2] != 'label' or (mod, s[0]) not in hname:
            hname[mod, s[0]] = s[1]
    ef, hf = [s for s in eu if s[2] == 'function' and s[3]], [s for s in here if s[2] == 'function' and s[3]]
    pairs = [(-1, 0, -1)] + rl.pairing(eu, here, ei, hi) + [(1 << 32, 0, 1 << 32)]
    m = {e: h for e, _, h in pairs}
    for (e0, _, h0), (e1, _, h1) in zip(pairs, pairs[1:]):
        a, b = [s for s in ef if e0 < s[0] < e1], [s for s in hf if h0 < s[0] < h1]
        if len(a) == len(b):
            m.update((x[0], y[0]) for x, y in zip(a, b))
        elif a or b:
            gaps.append((mod, [s[1] for s in a], [s[1] for s in b]))
    fmap[mod] = m
    sizes = {s[0]: s[3] for s in ef}
    starts = sorted(x for x in m if x in sizes)
    hsizes = {s[0]: s[3] for s in hf}
    import bisect
    for line in (ecfg / f'{sub}relocs.txt').read_text().splitlines():
        r = rl.REL.match(line)
        if not r or r[2] != 'load':
            continue
        f = int(r[1], 16)
        i = bisect.bisect_right(starts, f) - 1
        if i < 0 or f >= starts[i] + sizes[starts[i]] or sizes[starts[i]] != hsizes.get(m[starts[i]]):
            continue
        h = m[starts[i]] + f - starts[i]
        w, plus = hi.word(h), int(r[4], 16) if r[4] else 0
        if 0x01ff8000 <= w < 0x02800000:
            votes.setdefault(ei.word(f) - plus, []).append(w - plus)
data = {k: max(set(v), key=v.count) for k, v in votes.items()}
keys = sorted(data)


def place(mod, addr, guess=False):
    for m in dict.fromkeys((mod, 'main', 'itcm')):
        if addr in fmap[m] and (m, fmap[m][addr]) in hname:
            return m, fmap[m][addr]
    if addr in data:
        t = data[addr]
    else:
        i = bisect.bisect_left(keys, addr)
        if not 0 < i < len(keys) or data[keys[i]] - keys[i] != data[keys[i - 1]] - keys[i - 1]:
            if not guess or not keys:
                return None
            i = min(i, len(keys) - 1)  # a guess: litshift.py then reads the right address in the ROM
        t = addr + data[keys[i]] - keys[i]
    return next(((m, t) for m in dict.fromkeys((mod, 'main', 'itcm')) if (m, t) in hname), (mod, t))


def main():
    import os
    os.chdir(home)
    sys.path.insert(0, str(ROOT.parent.parent / 'studio/gametools'))
    import hunt
    left = set(hunt.unmatched_sizes()) - hunt.matched_names()
    back = {hname[m, h]: (m, e) for m in fmap for e, h in fmap[m].items() if (m, h) in hname}
    eun = {(m, a): n for n, (m, a) in ename.items()}
    files = {p.stem: p for p in (ROOT / 'src').rglob('*.c*')}
    for (_, a), s in eun.items():  # a C++ name whose file is named after the address
        if s not in files and f'func_{a:08x}' in files:
            files[s] = files[f'func_{a:08x}']
    prof = dict(l.split(None, 1) for l in (ROOT / 'config/eu/compilers.txt').read_text().splitlines() if l.startswith('src/'))
    out.mkdir(parents=True, exist_ok=True)
    miss, no = {}, []
    shared = {m[1]: m[0] for m in re.finditer(r'^extern [^;]*?\b(data_\w+)[^;]*;', (ROOT / 'include/globals.h').read_text(
        encoding='utf-8'), re.M)}
    tok = re.compile(r'\b[A-Za-z_]\w*\b')
    addr = re.compile(r'^(.*?)(0[12][0-9a-f]{6})(.*)$')
    for n in sorted(left):
        dn = eun.get(back.get(n))
        f = files.get(dn)
        if f is None:
            no.append((n, dn))
            continue
        mod, lost, decl = back[n][0], [], {}
        text0 = f.read_text(encoding='utf-8')

        def one(m):
            s = m[0]
            if s in ename:
                t = place(ename[s][0], ename[s][1])
                if t:
                    return hname.get(t, addr.sub(lambda q: q[1] + f'{t[1]:08x}' + q[3], s))
            a = addr.match(s)
            if a:
                t = place(mod, int(a[2], 16))
                if t is None:
                    lost.append(s)
                    t = place(mod, int(a[2], 16), True)
                    if t is None:
                        return s
                    if s in shared:
                        decl.setdefault(s, shared[s].replace(s, a[1] + f'{t[1]:08x}' + a[3]))
                return a[1] + f'{t[1]:08x}' + a[3]
            return s
        text = tok.sub(one, text0)
        for s, line in decl.items():  # a global of globals.h that this version's header does not have
            if not re.search(r'^extern[^;]*\b' + s + r'\b', text0, re.M):
                text = re.sub(r'((?:^#include .*\n)+)', lambda m: m[1] + '\n' + line + '\n', text, count=1, flags=re.M)
        (out / (n + f.suffix)).write_text(text, encoding='utf-8', newline='\n')
        rel = f.relative_to(ROOT).as_posix()
        miss[n] = {'status': 'twin', 'profile': ' '.join(prof.get(rel, '2.0/sp1p5').split()), 'donor': dn, 'lost': lost}
    (out / 'miss.json').write_text(json.dumps(miss, indent=0))
    print(f'{len(miss)} twins of {len(left)} unmatched; without: {no}')
    print('gaps', gaps[:20])
    print('symbols not located', {k: v['lost'] for k, v in miss.items() if v['lost']})


if __name__ == "__main__":
    main()
