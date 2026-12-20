# Matching tools

These tools help you match one function ([`docs/matching.md`](../../docs/matching.md)).
They compile a C file the way `make` compiles it, and compare the result
with the retail code. Only `make` proves a match. The tools mask the
relocated fields, so a wrong symbol can look correct.

## Before you start

1. Run the tools in WSL or Linux, from the repo root.
2. Run `make` first. For JP, also run `make VERSION=jp`. The tools read the
   linked ELFs and the retail images in `build/`.
3. Use Python 3.8 or later. The tools use the standard library only.

The tools read the tool paths, the flags and the per-file settings
(`CDK_FILES`, `NOSPLIT_FILES`, `REORDER_FILES` and the others) from the
`Makefile`. They find a function by its name, or by the address in its
`func_XXXXXXXX` name, in the ELF of its image. They read the retail words
from the retail image, so a function in a `c` segment works too. All
output goes to `build/match/<version>/`. Git ignores that folder.

## Common options

| Option | Does |
|---|---|
| `--version us\|jp` | Selects the disc. The default is `us`. |
| `--image NAME` | Selects the image: `exe` or an overlay (`sm`). The tools find it from the path or the ELFs. Give it for a draft outside `src/` on JP. |
| `--cc1-flags="..."` | Adds flags for `cc1`. Write the `=`, because the flags start with `-`. |
| `--as-file src/...` | Uses the `Makefile` settings of this file. |
| `-I DIR` | Adds an include folder. |

A draft outside `src/` gets the settings of the file with the same name in
its image, and an include path for the folder of that image.

## Tools

| Tool | Does |
|---|---|
| `try.py FILE.c` | Compiles the file and compares each function with the retail function. Prints the rows that differ and a count. `-q` prints the count only. `--aligned` aligns the two with difflib, so an insert counts once and not as a shift. `--range A:B` counts only the rows at retail index A to B-1. `--block A:B` compares one part of a large function (see below). `--loose` ignores the registers. `--func` and `--addr` select one function. |
| `dump.py FILE.c` | Writes the RTL dumps of `cc1` (cse, loop, combine, sched, lreg, greg) and prints their paths. |
| `pri.py FILE.c` | Lists each pseudo register with its references, life, priority `floor_log2(refs) * refs / life` and hard register. `--saved` shows saved registers only. `--uids A:B` shows the pseudos set in those insns, with the source of each set. |
| `perm.py FILE.c START:COUNT...` | Tries each order of the lines of each block, compiles each variant and stops at 0. `--same` uses one order for all blocks. `--move` moves one line only. |
| `forms.py FILE.c PAIRS` | Tries each combination of other forms of some texts. `PAIRS` is JSON or plain text (see the tool's help). |
| `twins.py NAME...` | Finds functions with the same opcodes: a matched sibling or a copy. `--other` searches the other disc. `--c FILE.c` compiles a file and searches for it. |
| `jpport.py seg`, `rodata`, `syms` | Helps to port a US match to JP: adds a `c` segment, adds a `.rodata` split, and finds the JP address of each symbol from the relocations. |
| `m2c.py NAME` | Runs the pinned m2c on the asm of a function and prints a first draft of the C. |
| `common.py` | Holds the shared code. Do not run it. |

Each tool prints its full help with `--help`.

## Examples

Compare a matched file. The tool prints 0:

```sh
python3 tools/match/try.py src/main/8001AF98.c -q
```

Compare a draft and align the rows:

```sh
python3 tools/match/try.py drafts/us/sm/800CCD78.c --aligned
```

Write the RTL dumps:

```sh
python3 tools/match/dump.py src/main/8001AF98.c
```

Show the saved registers and their priority:

```sh
python3 tools/match/pri.py drafts/us/main/8001365C.c --saved
```

Try each order of lines 63 to 68:

```sh
python3 tools/match/perm.py src/job/vs/800BBC78.c 63:6
```

Try other forms. Write `pairs.txt` with one line for each text:

```text
v -= 10; => v -= 10; || v = v - 10;
```

```sh
python3 tools/match/forms.py src/job/vs/800BBC78.c pairs.txt
```

Find the siblings of a function on the US disc, and its twin on the JP
disc:

```sh
python3 tools/match/twins.py sm:func_800CCD78
python3 tools/match/twins.py sm:func_800CCD78 --other
```

Find the JP twin of a US match with the JP compiler:

```sh
python3 tools/match/twins.py --c src/job/vs/800BBC78.c --version jp
```

Port a match to JP. Check the symbols first, then add the segment and the
symbols:

```sh
python3 tools/match/jpport.py syms src/job/vs/800BBC78.c --addr 800B9E78
python3 tools/match/jpport.py seg config/job/vs.jp.yaml 0x800B9E78 0x800BA29C 800BBC78
python3 tools/match/jpport.py syms src/job/vs/800BBC78.c --addr 800B9E78 --write
```

Then run `make` and `make VERSION=jp`.

Make a first draft of an unmatched function:

```sh
python3 tools/match/m2c.py Breed_Menu
```

## Compare one part of a large function

Use `--block A:B` when a draft has only some parts of a large function.
`A` and `B` are retail indexes or US addresses, as for `--range`. The tool
does these steps:

1. It finds the part of our code that is most like retail words `A` to
   `B-1`.
2. It aligns that part with the retail words, as `--aligned` does.
3. It removes our rows before and after the part. These rows are other
   parts of our function.

Add `--loose` to ignore the register fields. A base register `$sp` stays,
so a frame offset stays visible. The loose count shows the shape of the
part: the opcodes, the constants and the frame offsets.

```sh
python3 tools/match/try.py drafts/us/vs/8009FCE0.c --block 0x800A7C10:0x800A8050 --loose
```

Read the rows at the two ends of the part. Code that is near the edge of
a part can belong to the next part. The alignment can also move by one row
on code that repeats.

Only the full function can give the correct registers and spill slots.
Thus, make the loose count small for each part first. Then make the
registers correct when all parts are in the draft.

## Rules

- Keep a draft out of `src/` until it matches. A C file that does not match
  in a segment breaks the link.
- `jpport.py syms --write` adds a name to one map only, and only if no
  map has it. If it prints `ADDR-TAKEN` or `MISMATCH`, decide by hand.
- Never write the output of `m2c.py` or `try.py` to a tracked file. It
  holds code from the disc.
