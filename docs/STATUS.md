# Status

What is true today. Update this file when something changes. Do not keep
history here: git keeps it.

Last updated: 2026-12-18.

| Area | State |
|---|---|
| Repo | Scaffold: docs, `tools/disc.py`, `tools/codegen_fingerprint.py`, CI (DCO and game-data checks). `tools/check-game-data.sh` also rejects splat output and runs as a pre-commit hook (`.githooks/`). |
| Layout | US-first source layout. JP will be a region map (PLAN section 2). |
| Wiki | Jekyll site on the `wiki` branch, published by GitHub Pages. |
| Discs | US and JP dumps identified and compared ([`discs.md`](discs.md)). |
| Overlays | All seven `JOB/*.X` are code overlays at one base for each disc ([`overlays.md`](overlays.md)). |
| Toolchain | GCC 2.8.x, `-O2 -G0`, ASPSX 2.56 or later, no division traps. SDK PsyQ 4.3 (US) and 4.2 (JP). No byte-identical function yet ([`toolchain.md`](toolchain.md)). |
| Split | Not started. No `splat` config yet. |
| Matching | 0 functions. |
| Native build | Not started. |
| Launcher | Not started. |
