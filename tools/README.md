# Tools

| Tool | Does |
|---|---|
| `disc.py ls DISC [--hash]` | Lists a disc's files with their LBA and size, and the boot exe from `SYSTEM.CNF`. |
| `disc.py compare A B [--all]` | Compares two discs file by file. The boot exes are paired by role. |
| `disc.py extract DISC FILE... --out DIR` | Copies files off a disc. Use an ignored `DIR` (`build/`). |

`DISC` is a `.cue` (the first data track is read) or a cooked `.iso`. Python
3.8 or later, standard library only.
