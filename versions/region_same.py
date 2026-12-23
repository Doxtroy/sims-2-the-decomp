"""region_same.py ID EU:ADDR... : port EU sources whose code is the same in a region (position known), whatever their
flags (-nointerworking): own name, then each reference takes the name of the address this version's ROM holds.
Writes versions/ID/build/hunt/same/ + results.json (submit-many). Run from versions/ID/."""
import json
import re
import sys
from pathlib import Path

sys.path[:0] = [r'D:/... logiciel/decomp/decomp ds/studio/gametools/prototypes', r'D:/... logiciel/decomp/decomp ds/studio/gametools']
import romcmp  # noqa: E402

out = Path('build/hunt/same')
out.mkdir(parents=True, exist_ok=True)
syms, _, _ = romcmp.game()
at = {}
for n, (mod, a, *_r) in syms.items():
    if mod == 'main':
        at.setdefault(a, n)
prof = dict(x.rstrip().split(' ', 1) for x in open('../../config/eu/compilers.txt', encoding='utf8') if ' ' in x)
res = {}
for pair in sys.argv[1:]:
    eu, addr = pair.split(':')
    f = Path(f'../../src/auto/{eu}.c')
    name, p = at[int(addr, 16)], prof[f'src/auto/{eu}.c']
    t = re.sub(r'\b%s\b' % eu, name, f.read_text(encoding='utf8'))
    r = romcmp.compare(name, t, p)
    missing = []
    if r and r['wrong']:
        new = {}
        for s, w in r['wrong'].items():
            w = w if isinstance(w, int) else min(w)
            new[s] = at.get(w) or missing.append((s, hex(w))) or s
        t = re.sub(r'\b(%s)\b' % '|'.join(map(re.escape, new)), lambda m: new[m[1]], t)
        r = romcmp.compare(name, t, p)
    print(name, p, r and {k: r[k] for k in ('diffs', 'size', 'target_size', 'wrong', 'unknown')}, missing)
    if r and not r['diffs'] and not r['wrong'] and r['size'] == r['target_size']:
        (out / f'{name}.c').write_text(t, encoding='utf8', newline='\n')
        res[name] = {'status': 'match', 'match': True, 'profile': p, 'k': [0, 0]}
(out / 'results.json').write_text(json.dumps(res, indent=1), encoding='utf8')
