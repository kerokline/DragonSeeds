# Status

What is true today. Update this file when something changes. Do not keep
history here: git keeps it.

Last updated: 2026-12-20.

| Area | State |
|---|---|
| Repo | Docs, `tools/`, a `Makefile` (WSL or Linux), CI (DCO and game-data checks). `tools/check-game-data.sh` also rejects splat output and runs as a pre-commit hook (`.githooks/`). |
| Layout | One source tree that follows the US exe. JP is a region map: `config/symbol_addrs.jp.txt` for the exe, `config/job/<name>.symbol_addrs.jp.txt` for each overlay, and `VERSION_JP` conditionals where the code differs (PLAN section 2). |
| Wiki | Jekyll site on the `wiki` branch, published by GitHub Pages. Its Status page shows the output of `tools/progress.py`. |
| Discs | US and JP dumps identified and compared ([`discs.md`](discs.md)). |
| Overlays | All seven `JOB/*.X` are code overlays at one base for each disc ([`overlays.md`](overlays.md)). The splits confirm the US base `0x8009D718` and the JP base `0x8009BB38`. |
| Toolchain | GCC 2.8.1, `-O3 -G0` (the `Makefile` uses `-O2`, which gives the same code for one-function files), maspsx as ASPSX 2.56, no division traps. SDK PsyQ 4.3 (US) and 4.2 (JP). Confirmed by a byte-identical function ([`toolchain.md`](toolchain.md)). Some files use other settings: the LZSS file uses GCC 2.7.2, one US file uses division traps, and three US `JOB/DM.X` files are assembled in reorder mode (`toolchain.md`, section 6). |
| Pins | Every tool is pinned with a SHA-256 in `tools/setup.sh` and `tools/requirements.txt`. A clean `sh tools/setup.sh && make` in WSL prints `OK`. |
| Split | `config/slus_007.34.yaml` splits the US exe into rodata, text, data and BSS. `make` rebuilds `SLUS_007.34` to its retail SHA-1. Each US `JOB/*.X` has its own config in `config/job/`, and `make` rebuilds all seven to their retail SHA-1. CI has no disc, so it does not run `make`. |
| Matching | US exe: 136 of 146 game functions, 0 of 938 SDK functions (`tools/progress.py`). US overlays: 343 of 399 functions (CM 12/16, DM 65/70, O1 5/5, SM 139/165, TM 16/18, VM 17/19, VS 89/106). Round 1 added 169 functions, round 2 (2026-12-18) added 179, round 3 (2026-12-19) added 77, round 4 (2026-12-19) added 45, and round 5 (2026-12-20) added 8. 21 US functions and 4 JP twins have a form that only steers the compiler ([`refactor-targets.md`](refactor-targets.md)). Every C file holds one function. Some US files need their own compiler or flags ([`toolchain.md`](toolchain.md), section 6). Twelve libgcc soft-float helpers in the US exe have names (`config/job/sm.symbol_addrs.us.txt`). |
| Counts | Overlay counts are confirmed (399). The SDK count is 927, not 938: splat has 4 zero-size labels and 8 false splits, and misses the BIOS stub `0x8004B4C0` (US). `tools/progress.py` still shows 938. The exe split puts 139 game functions in `0x80012F08`-`0x8001E2E0`. `progress.py` counts 146, because it also counts the code after the SDK range. |
| Files | The US exe game code is split into 8 source files ([`exe-files.md`](exe-files.md)). `0x80018218`-`0x8001BF7C` (75 functions) is not split yet. The library is not split into objects. |
| JP | `make VERSION=jp` rebuilds `SLPS_015.14` and the seven JP `JOB/*.X` to their retail SHA-1. JP C is compiled with Cygnus GCC `cygnus-2.7.2-970404` ([`toolchain.md`](toolchain.md), section 5), except the files that the JP block of the `Makefile` lists. 464 functions match (exe 131/140, CM 12/16, DM 65/70, O1 5/5, SM 135/165, TM 14/18, VM 15/19, VS 87/104, from `tools/progress.py --version jp`). Round 1 ported 167, round 2 ported 176, round 3 (2026-12-19) ported 75, round 4 (2026-12-19) ported 39, and round 5 (2026-12-20) ported 7. 5 US matches have no JP twin. 7 US matches are not ported yet: TM `0x800A5B94` and `0x800A35E8`, VM `0x8009E290` and `0x800A5FB4`, and SM `0x800C1D68`, `0x800CD6C4` and `0x800BCF50` ([`matching.md`](matching.md), "Porting to JP"). 136 C files need a `VERSION_JP` conditional ([`discs.md`](discs.md)). |
| Text | The US glyph codes for letters and digits are decoded, and `tools/glyphtext.py` dumps every US text table to `build/`. The subject of each table tells what each overlay is, and `tools/textxref.py` lists the functions that use each table ([`text.md`](text.md)). 103 functions and objects have names, with the evidence for each in [`names.md`](names.md). JP codes are not decoded. |
| Breeding | The path from the species, the phrase and the name to the record of a new dragon is traced on US ([`breeding.md`](breeding.md)). Six record fields have a measured meaning, and five more are the growth rates. The form is traced: a stage and a path select one of 11 forms, and record offset `0x66` selects the first branch. The function that fills the record is not matched. The fan research is compared: 251 of 256 phrase rows, all species differences and all type lists are the same as the game's tables. |
| Native build | Not started. |
| Launcher | Not started. |
