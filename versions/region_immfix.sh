#!/bin/bash
# region_immfix.sh ID... : after region_sync.sh, fixes the EU files that miss only by constants (struct offsets
# shifted in this version, immediates and pool words) with prototypes/immfix.py, submits, commits, reports.
V="$(cd "$(dirname "$0")" && pwd)"; DS="$(cd "$V/../../.." && pwd)"; source "$DS/env.sh" >/dev/null 2>&1
G="$DS/studio/gametools"
TRAILER='Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>'
say() { echo "$(date '+%m-%d %H:%M') $*" >> "$V/zones_chain.log"; }
for id in "$@"; do
  cd "$V/$id" || continue
  ver=$(ls config | head -1); L="build/region_immfix.log"; : > "$L"
  step() { echo "== $*" >> "$L"; "$@" >> "$L" 2>&1; }
  rm -rf build/hunt/twinport; step python "$G/prototypes/twinport.py" build/hunt/twinport --from ../..
  for d in build/hunt/portsame/miss build/hunt/portsame build/hunt/twinport; do
    rm -rf "$d/fixed"
    step python "$G/prototypes/immfix.py" "$d" -j 8
    [ -s "$d/fixed/results.json" ] && step python "$G/workbench.py" submit-many "$d/fixed"
  done
  step python "$G/workbench.py" commit
  if git log -1 --format=%s | grep -q "^Match"; then
    git log -1 --format=%B > build/msg.txt; grep -q "$TRAILER" build/msg.txt || printf '\n%s\n' "$TRAILER" >> build/msg.txt
    git commit -q --amend -F build/msg.txt
  fi
  python tools/configure.py "$ver" > /dev/null 2>&1
  python tools/match.py progress --rebuild >> "$L" 2>&1
  gzip -9 -n -c "build/$ver/report.json" > progress/report.json.gz
  git add -- progress/report.json.gz README.md && git commit -q -m "$id: progress report" -m "$TRAILER" -- progress/report.json.gz README.md
  say "$id: immfix done $(grep -o '\*\*[0-9.]*%\*\* of the code[^|]*· [0-9/]* functions' README.md | head -1)"
done
