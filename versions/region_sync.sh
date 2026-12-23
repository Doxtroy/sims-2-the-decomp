#!/bin/bash
# region_sync.sh ID... : brings the new EU matches (root project) to the region versions, one at a time.
# Step 3 of zones_chain.sh only, with sources limited to the EU project (--only-games sims-2-the: clones from other
# games can bring a file that shifts an overlay and roll the whole batch back, HoM 2026-11-29):
#   clone_match (main) + clone_overlays --from .. (overlays, ITCM) + portsame (same name in the EU, e.g. same address)
#   -> agentround / submit-many (ROM rebuilt) -> workbench commit (full verify) -> report. Local commits, never a push.
V="$(cd "$(dirname "$0")" && pwd)"; DS="$(cd "$V/../../.." && pwd)"; source "$DS/env.sh" >/dev/null 2>&1
G="$DS/studio/gametools"
TRAILER='Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>'
SUM="$V/zones_chain.log"
say() { echo "$(date '+%m-%d %H:%M') $*" >> "$SUM"; }
for id in "$@"; do
  cd "$V/$id" || continue
  ver=$(ls config | head -1); L="build/region_sync.log"; mkdir -p build; : > "$L"
  step() { echo "== $*" >> "$L"; "$@" >> "$L" 2>&1; }
  say "$id: sync start $(grep -o '\*\*[0-9.]*%\*\* of the code[^|]*· [0-9/]* functions' README.md | head -1)"
  step python "$G/clone_match.py" --other-games --only-games sims-2-the --commit -j 8
  rm -rf build/hunt/b1 build/hunt/clone_ov build/hunt/portsame
  mkdir -p build/hunt/b1/a1
  step python "$G/prototypes/clone_overlays.py" build/hunt/clone_ov --from .. -j 8
  cp build/hunt/clone_ov/a1/*.c build/hunt/clone_ov/a1/*.cpp build/hunt/b1/a1/ 2>/dev/null
  step python "$G/agentround.py" build/hunt/b1 -j 8
  step python "$G/prototypes/portsame.py" build/hunt/portsame --from ../.. --pair-order -j 8
  [ -f build/hunt/portsame/results.json ] && step python "$G/workbench.py" submit-many build/hunt/portsame
  step python "$G/workbench.py" commit
  if git log -1 --format=%s | grep -q "^Match"; then
    git log -1 --format=%B > build/msg.txt; grep -q "$TRAILER" build/msg.txt || printf '\n%s\n' "$TRAILER" >> build/msg.txt
    git commit -q --amend -F build/msg.txt
  fi
  python tools/configure.py "$ver" > /dev/null 2>&1
  python tools/match.py progress --rebuild >> "$L" 2>&1
  gzip -9 -n -c "build/$ver/report.json" > progress/report.json.gz
  git add -- progress/report.json.gz README.md && git commit -q -m "$id: progress report" -m "$TRAILER" -- progress/report.json.gz README.md
  say "$id: sync done $(grep -o '\*\*[0-9.]*%\*\* of the code[^|]*· [0-9/]* functions' README.md | head -1)"
done
say "region_sync finished"
