# The Sims 2 - Hachamecha Hotel Life decompilation (Japan, `ASJJ`)

Nintendo DS, game code `ASJJ`. Matching decompilation with Metrowerks mwccarm (compiler version still to be identified: `python tools/probe_compiler.py`).

No game assets in this repository: see `extract/README.md`.

## Progress

<!-- progress:start -->
`████████████████████` **100.00%** of the code matched · data 100.00% · 5061/5061 functions

| Part of the code | Files | Functions | Share of all code |
|---|---|---|---|
| Auto-matched (raw m2c output, to clean up) | 4950 | 4950/4950 | 98.28% |
| Reused from other decompilations, not merged into files yet | 110 | 110/110 | 1.72% |
| NitroSDK (Nintendo's system library) | 1 | 1/1 | 0.00% |
| Game code: `src/data/` | 3031 | 0/0 | 0.00% |

*Updated 2026-12-23 by `python tools/match.py progress` ([DS Decomp Studio](https://github.com/liolu/ds-decomp-studio)). A function counts only when it compiles to the exact same bytes and the ROM still rebuilds byte for byte.*
<!-- progress:end -->

```shell
cd versions/ASJJ
python tools/configure.py jp
ninja
python tools/match.py status
```

Same game as the EU project at the root of this repository (`ASJP`), another region: see `../README.md` and `AGENTS.md`. Functions were first copied from the EU matches (`clone_match.py`), each one checked byte for byte.
