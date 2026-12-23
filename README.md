# The Sims 2 decompilation (Nintendo DS)

<!-- bytematch:start -->
[![Code](https://bytematch.dev/liolu/sims-2-the-decomp.svg?label=Code&measure=matched_code_percent)](https://bytematch.dev/liolu/sims-2-the-decomp) [![Data](https://bytematch.dev/liolu/sims-2-the-decomp.svg?label=Data&measure=matched_data_percent)](https://bytematch.dev/liolu/sims-2-the-decomp) [![Functions](https://bytematch.dev/liolu/sims-2-the-decomp.svg?label=Functions&measure=matched_functions)](https://bytematch.dev/liolu/sims-2-the-decomp)
<!-- bytematch:end -->

Matching decompilation of The Sims 2 for Nintendo DS, in its **three versions: Europe, USA and Japan**. All three are at
**100 %**: every function and all the data compile back to the original bytes, and each ROM is rebuilt identical to the
original.

## Versions

| Region | Game code | Title | Folder | Code | Data | Functions |
|---|---|---|---|---|---|---|
| Europe | `ASJP` | The Sims 2 | `/` (root) | [![Code](https://bytematch.dev/liolu/sims-2-the-decomp.svg?label=Code&measure=matched_code_percent&version=ASJP)](https://bytematch.dev/liolu/sims-2-the-decomp) | [![Data](https://bytematch.dev/liolu/sims-2-the-decomp.svg?label=Data&measure=matched_data_percent&version=ASJP)](https://bytematch.dev/liolu/sims-2-the-decomp) | [![Functions](https://bytematch.dev/liolu/sims-2-the-decomp.svg?label=Functions&measure=matched_functions&version=ASJP)](https://bytematch.dev/liolu/sims-2-the-decomp) |
| USA | `ASJE` | The Sims 2 | [`versions/ASJE`](versions/ASJE/README.md) | [![Code](https://bytematch.dev/liolu/sims-2-the-decomp.svg?label=Code&measure=matched_code_percent&version=The%20Sims%202%20%28USA%29)](https://bytematch.dev/liolu/sims-2-the-decomp/The%20Sims%202%20%28USA%29) | [![Data](https://bytematch.dev/liolu/sims-2-the-decomp.svg?label=Data&measure=matched_data_percent&version=The%20Sims%202%20%28USA%29)](https://bytematch.dev/liolu/sims-2-the-decomp/The%20Sims%202%20%28USA%29) | [![Functions](https://bytematch.dev/liolu/sims-2-the-decomp.svg?label=Functions&measure=matched_functions&version=The%20Sims%202%20%28USA%29)](https://bytematch.dev/liolu/sims-2-the-decomp/The%20Sims%202%20%28USA%29) |
| Japan | `ASJJ` | The Sims 2 - Hachamecha Hotel Life | [`versions/ASJJ`](versions/ASJJ/README.md) | [![Code](https://bytematch.dev/liolu/sims-2-the-decomp.svg?label=Code&measure=matched_code_percent&version=The%20Sims%202%20-%20Hachamecha%20Hotel%20Life%20%28Japan%29)](https://bytematch.dev/liolu/sims-2-the-decomp/The%20Sims%202%20-%20Hachamecha%20Hotel%20Life%20%28Japan%29) | [![Data](https://bytematch.dev/liolu/sims-2-the-decomp.svg?label=Data&measure=matched_data_percent&version=The%20Sims%202%20-%20Hachamecha%20Hotel%20Life%20%28Japan%29)](https://bytematch.dev/liolu/sims-2-the-decomp/The%20Sims%202%20-%20Hachamecha%20Hotel%20Life%20%28Japan%29) | [![Functions](https://bytematch.dev/liolu/sims-2-the-decomp.svg?label=Functions&measure=matched_functions&version=The%20Sims%202%20-%20Hachamecha%20Hotel%20Life%20%28Japan%29)](https://bytematch.dev/liolu/sims-2-the-decomp/The%20Sims%202%20-%20Hachamecha%20Hotel%20Life%20%28Japan%29) |

Each version is a complete project, with its own `config/`, `src/` and `tools/`. How the USA and Japanese versions were
made from the European one: [`versions/README.md`](versions/README.md).

"100 %" means byte-identical, not finished: many functions still have raw names and code to clean up, and a small part is
kept in assembly.

## Build

No game assets in this repository: you need your own ROM. The file name and SHA1 expected for each version are in its
`extract/README.md`.

| Region | Your ROM goes in | SHA1 of the ROM |
|---|---|---|
| Europe | [`extract/`](extract/README.md) | `7148355a2006184a34446433f0b1cfe8f38cdf0a` |
| USA | [`versions/ASJE/extract/`](versions/ASJE/extract/README.md) | `6fb4405fe12914df8618bc13f4eee96c7630f854` |
| Japan | [`versions/ASJJ/extract/`](versions/ASJJ/extract/README.md) | `844fe1a7f2d32cb6144585a50a20bf411169a81e` |

Europe, from the root of the repository:

```shell
python tools/configure.py eu
ninja
python tools/match.py status
```

USA:

```shell
cd versions/ASJE
python tools/configure.py usa
ninja
python tools/match.py status
```

Japan:

```shell
cd versions/ASJJ
python tools/configure.py jp
ninja
python tools/match.py status
```

The game was compiled with Metrowerks mwccarm, mostly version 1.2/sp2p3; the version used for each file is in
`config/*/compilers.txt`.

## Progress (Europe)

<!-- progress:start -->
`████████████████████` **100.00%** of the code matched · data 100.00% · 5061/5061 functions

| Part of the code | Files | Functions | Share of all code |
|---|---|---|---|
| Auto-matched (raw m2c output, to clean up) | 4922 | 4922/4922 | 96.88% |
| Reused from other decompilations, not merged into files yet | 138 | 138/138 | 3.12% |
| NitroSDK (Nintendo's system library) | 1 | 1/1 | 0.00% |
| Game code: `src/data/` | 3226 | 0/0 | 0.00% |

*Updated 2026-12-23 by `python tools/match.py progress` ([DS Decomp Studio](https://github.com/liolu/ds-decomp-studio)). A function counts only when it compiles to the exact same bytes and the ROM still rebuilds byte for byte.*
<!-- progress:end -->

The same table for the other versions: [USA](versions/ASJE/README.md#progress), [Japan](versions/ASJJ/README.md#progress).

## Contributing

See `AGENTS.md` for the rules. Created from the rayman-rr template.
