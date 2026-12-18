# Tools

| Tool | Does |
|---|---|
| `disc.py ls DISC [--hash]` | Lists a disc's files with their LBA and size, and the boot exe from `SYSTEM.CNF`. |
| `disc.py compare A B [--all]` | Compares two discs file by file. The boot exes are paired by role. |
| `disc.py extract DISC FILE... --out DIR` | Copies files off a disc. Use an ignored `DIR` (`build/`). |
| `check-game-data.sh [--staged]` | Rejects game data in git: disc files, PS-X exes, splat output, dumped data tables. CI runs it on every tracked file. The pre-commit hook runs it on staged files. |
| `codegen_fingerprint.py FILE [--raw --base ADDR] [--start A --end B]` | Counts how global addresses and divisions are compiled, to tell PS1 compilers apart (`docs/toolchain.md`). |

`DISC` is a `.cue` (the first data track is read) or a cooked `.iso`. Python
3.8 or later, standard library only.
