#!/bin/bash
# region_port.sh ID : matching steps only (no commit, so the regions can run at the same time):
# portsame, then twinport / immfix on what is left -> one submit-many. Commit with `workbench.py commit`.
V="$(cd "$(dirname "$0")" && pwd)"; DS="$(cd "$V/../../.." && pwd)"; source "$DS/env.sh" >/dev/null 2>&1
G="$DS/studio/gametools"; cd "$V/$1" || exit 1
L="build/region_port.log"; : > "$L"
step() { echo "== $(date +%H:%M:%S) $*" >> "$L"; "$@" >> "$L" 2>&1; }
rm -rf build/hunt/portsame build/hunt/twinport build/hunt/port_all
step python "$G/prototypes/portsame.py" build/hunt/portsame --from ../.. --pair-order -j 6
cp build/hunt/portsame/miss.json build/hunt/portsame/miss/ 2>/dev/null
step python "$G/prototypes/twinport.py" build/hunt/twinport --from ../..
for d in build/hunt/portsame/miss build/hunt/twinport; do step python "$G/prototypes/immfix.py" "$d" -j 6; done
step python - <<'P'
import json, shutil
from pathlib import Path
out = Path('build/hunt/port_all'); out.mkdir(parents=True); res = {}
for d in ('build/hunt/portsame', 'build/hunt/portsame/miss/fixed', 'build/hunt/twinport/fixed'):
    f = Path(d) / 'results.json'
    for n, r in (json.loads(f.read_text()) if f.exists() else {}).items():
        src = next((Path(d) / (n + e) for e in ('.c', '.cpp') if (Path(d) / (n + e)).exists()), None)
        if n not in res and src and r.get('status') == 'match':
            shutil.copy(src, out / src.name); res[n] = r
(out / 'results.json').write_text(json.dumps(res, indent=0)); print(len(res), 'to submit')
P
[ -n "$NOSUBMIT" ] || step python "$G/workbench.py" submit-many build/hunt/port_all
echo "== done" >> "$L"; tail -4 "$L"
