"""region_batch.py ID OUT DIR... : gathers the matches found in DIR... into OUT for `workbench.py submit-many`.

Every file is compared again with the ROM, relocations included (prototypes/romcmp.py); only exact ones are kept.
"""
import json
import os
import re
import shutil
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
os.chdir(ROOT / 'versions' / sys.argv[1])
G = ROOT.parent.parent / 'studio/gametools'
sys.path[:0] = [str(G), str(G / 'prototypes')]
import hunt  # noqa: E402
import romcmp  # noqa: E402

out, res, bad = Path(sys.argv[2]), {}, []
shutil.rmtree(out, ignore_errors=True)
out.mkdir(parents=True)
syms, done = romcmp.game()[0], hunt.matched_names()
files = {f.stem: (f, d) for d in map(Path, sys.argv[3:]) for f in d.glob('*.c*')}


def one(n):
    f, d = files[n]
    t = f.read_text(encoding='utf-8')
    r = json.loads((d / 'results.json').read_text()) if (d / 'results.json').exists() else {}
    m = re.match(r'/\* compiler: (.*?)\s*\*/', t)
    prof = m[1] if m else r.get(n, {}).get('profile', '2.0/sp1p5')
    return n, f, t, prof, romcmp.compare(n, t, prof)


romcmp.game()
with ThreadPoolExecutor(6) as pool:
    for n, f, t, prof, q in pool.map(one, [n for n in files if n in syms and n not in done]):
        if q and not q['diffs'] and q['size'] == q['target_size']:
            (out / f.name).write_text(t, encoding='utf-8', newline='\n')
            res[n] = {'status': 'match', 'match': True, 'profile': prof, 'k': [0, 0]}
        else:
            bad.append(n)
(out / 'results.json').write_text(json.dumps(res, indent=0))
print(sys.argv[1], len(res), 'exact ->', out, '| already in:', len([n for n in files if n in done]), '| not exact:', bad,
      '| no symbol:', [n for n in files if n not in syms])
