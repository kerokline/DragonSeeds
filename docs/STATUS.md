# Status

What is true today. Update this file when something changes. Do not keep
history here: git keeps it.

Last updated: 2026-12-18.

| Area | State |
|---|---|
| Repo | Docs, `tools/`, a `Makefile` (WSL or Linux), CI (DCO and game-data checks). `tools/check-game-data.sh` also rejects splat output and runs as a pre-commit hook (`.githooks/`). |
| Layout | US-first source layout. JP will be a region map (PLAN section 2). |
| Wiki | Jekyll site on the `wiki` branch, published by GitHub Pages. Its Status page shows the output of `tools/progress.py`. |
| Discs | US and JP dumps identified and compared ([`discs.md`](discs.md)). |
| Overlays | All seven `JOB/*.X` are code overlays at one base for each disc ([`overlays.md`](overlays.md)). The US base `0x8009D718` is confirmed by the split. |
| Toolchain | GCC 2.8.1, `-O2 -G0`, maspsx as ASPSX 2.56, no division traps. SDK PsyQ 4.3 (US) and 4.2 (JP). Confirmed by a byte-identical function ([`toolchain.md`](toolchain.md)). |
| Pins | Every tool is pinned with a SHA-256 in `tools/setup.sh` and `tools/requirements.txt`. A clean `sh tools/setup.sh && make` in WSL prints `OK`. |
| Split | `config/slus_007.34.yaml` splits the US exe into rodata, text, data and BSS. `make` rebuilds `SLUS_007.34` to its retail SHA-1. Each US `JOB/*.X` has its own config in `config/job/`, and `make` rebuilds all seven to their retail SHA-1. CI has no disc, so it does not run `make`. |
| Matching | US exe: 1 of 146 game functions (`0x8001A938`), 0 of 938 SDK functions (`tools/progress.py`). US overlays: 0 of 399 functions. |
| Native build | Not started. |
| Launcher | Not started. |
