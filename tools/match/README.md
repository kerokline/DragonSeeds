# Matching tools

These tools help you match one function ([`docs/matching.md`](../../docs/matching.md)).
They compile a C file the way `make` compiles it, and compare the result
with the retail code. Only `make` proves a match. `try.py` masks the
relocated fields, so a wrong symbol can look correct. Run `reloc.py` to
check the symbols.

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

An object goes to the folder `<image>/<file>/` in `build/match/<version>/`.
For a file outside `src/`, the folder name also has a hash of the folder of
the file. Thus two files with the same name do not use one folder: `data.c` of
two images, or two copies of a draft. Do not run a tool two times at the same
time on one file with different flags.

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
| `try.py FILE.c` | Compiles the file and compares each function with the retail function. Prints the rows that differ and a count. `-q` prints the count only. `--aligned` aligns the two with difflib, so an insert counts once and not as a shift. `--range A:B` counts only the rows at retail index A to B-1. `--block A:B` compares one part of a large function. `--loose` ignores the registers. `--aligned --loose` gives the `loose` count of `--counts`. `--counts` adds four exact counts, and one of them ignores a swap of registers. `--window` and `--blocks` give these counts for fixed parts of a large function (see below). `--func` and `--addr` select one function. |
| `reloc.py FILE.c` | Resolves each relocation of the object, as the linker does, and compares each word with the retail word. It finds a wrong symbol, a wrong addend and a wrong jump table entry, which `try.py` masks. It compares `.rodata` too. Prints the rows that differ and a count. `-q` prints the count only. `--all` prints all relocations. `--aligned` also accepts a function with another length than retail. `--func` and `--addr` select one function. `--rodata ADDR` gives the retail address of the `.rodata`. |
| `pairs.py NAME` | Prints the JP twin of a US function and the evidence. `--jp` starts from the JP disc. `--counts` prints the totals. `--check` compares `config/pairs.txt` with the two builds. `--write` writes it again. |
| `dump.py FILE.c` | Writes the RTL dumps of `cc1` (cse, loop, combine, sched, lreg, greg) and prints their paths. |
| `pri.py FILE.c` | Lists each pseudo register with its references, life, priority `floor_log2(refs) * refs / life` and hard register. `--saved` shows saved registers only. `--uids A:B` shows the pseudos set in those insns, with the source of each set. |
| `perm.py FILE.c START:COUNT...` | Tries each order of the lines of each block, compiles each variant and stops at 0. `--same` uses one order for all blocks. `--move` moves one line only. |
| `forms.py FILE.c PAIRS` | Tries each combination of other forms of some texts. `PAIRS` is JSON or plain text (see the tool's help). |
| `twins.py NAME...` | Finds functions with the same opcodes: a matched sibling or a copy. `--other` searches the other disc. `--c FILE.c` compiles a file and searches for it. |
| `jpport.py seg`, `rodata`, `syms` | Helps to port a US match to JP: adds a `c` segment, adds a `.rodata` split, and finds the JP address of each symbol from the relocations. |
| `m2c.py NAME` | Runs the pinned m2c on the asm of a function and prints a first draft of the C. |
| `align.py` | Holds the edit distance, the register map and the block edges for `try.py`. Do not run it. |
| `common.py` | Holds the shared code. Do not run it. |
| `match_test.py` | Tests the tools. It needs no disc and no build. Run it after a change to a tool. CI runs it too. |

Each tool prints its full help with `--help`.

## Examples

`drafts/` holds no draft now, so the draft paths below only show the form.

Compare a matched file. The tool prints 0:

```sh
python3 tools/match/try.py src/main/80017F34.c -q
```

Compare a draft and align the rows:

```sh
python3 tools/match/try.py drafts/us/sm/800CCD78.c --aligned
```

Write the RTL dumps:

```sh
python3 tools/match/dump.py src/main/80017F34.c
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

Add `--loose` to ignore the register fields and the branch offsets. A base
register `$sp` stays, so a frame offset stays visible. The loose count shows the shape of the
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

### Exact counts

`--counts`, `--window` and `--blocks` use an exact edit distance, not
difflib. Each prints four counts. A count is the smallest number of rows
that differ. A row is a changed word, a word only in ours, or a word only in
retail. All four counts mask the relocated fields and the branch offsets.

| Count | Does |
|---|---|
| `loose` | Masks the register fields also, but not a base `$sp`. It shows the shape only. |
| `map` | Renames our registers with one map, then compares all fields. A swap of two registers counts 0. |
| `nospill` | Masks the offset of each load and store with base `$sp`. `--spill LO:HI` masks only the frame offsets `LO` to `HI-1`. |
| `strict` | Masks nothing else. |

If `loose` is 0 and `map` is small, only the registers are different. If
`map` is much smaller than `strict`, registers are swapped. The tool prints
the map with `--counts` and `--window`.

```sh
python3 tools/match/try.py src/job/vs/800BCB40.c --counts
```

The map is one-to-one. Saved registers map only to saved registers. The map
does not explain two operands in the other order.

### Compare a large function block by block

Use `--blocks` for a draft of a very large function. Give the first address
or index of each block, with commas between them. You can also give a file:

```text
0x8009FCE0 setup
0x8009FF24 effect1     # a comment
```

```sh
python3 tools/match/try.py drafts/us/vs/8009FCE0.c --blocks edges.txt --spill 0x1f0:0x318
```

The tool does these steps:

1. It aligns the two full functions once on the loose words.
2. It finds our index for each retail edge.
3. It moves our edge to the nearest index that no branch and no `j`
   crosses. It does not do this if a jump crosses the retail edge.
4. It compares each pair of parts, and prints one line for each block and
   the sum.

A change in one block changes only the count of that block, if the compiler
gives the same code for the other blocks. If an edge moves by more than 8
rows, the tool prints a note. Read the code at that edge.

To see the rows of one block, use `--window A:B`. The tool then finds our
part. To fix our part, give it: `--window A:B=C:D` compares retail rows `A`
to `B-1` with our rows `C` to `D-1`. `--show loose`, `map`, `nospill` or
`strict` selects the count for the rows.

```sh
python3 tools/match/try.py drafts/us/vs/8009FCE0.c --window 0x800A7C10:0x800A8050 --show map
```

With `-q`, these three options print only the four counts, in the order of
the table. A wrong branch target does not count. Only `make` proves a match.

## Check the symbols of a match

Run `reloc.py` when `try.py` prints 0:

```sh
python3 tools/match/reloc.py src/main/80012F08.c
python3 tools/match/reloc.py src/job/tm/8009E1E8.c --version jp -q
```

Each row shows our symbol and address, and the address and name that the
retail code uses. The exit status is 0 only when the count is 0.

- The length of each function must be the same as in retail. If it is not,
  the tool stops with an error. Use `try.py --aligned` first, or give
  `--aligned` (see below).
- `UNDEFINED` tells you that no symbol file and no ELF has the symbol. The
  tool prints the address that the retail words give. Check that address,
  then add the symbol to the correct map.
- The tool gets the position of the `.rodata` from the link map. If the
  function is not in a C file of the build, the tool calculates the position
  from the retail code, and tells you.
- `NOT CHECKED` tells you that the tool cannot find the position of a
  section. The count is then not 0. Give `--rodata ADDR`.
- `warning: ... is not in the last link` tells you that `make` can fail, also
  when the count is 0. An overlay link has only the symbols that its retail
  code refers to. Use such a symbol, and not its parent object. `try.py`
  prints this warning too. It goes to the error output.
- A count of 0 does not prove that the draft links. A missing `.rodata` or
  `pad` line in the config still needs `make`.

Use `--aligned` to check the symbols of a draft that does not have the retail
length:

```sh
python3 tools/match/reloc.py src/main/80012F08.c --aligned
```

The tool aligns the two functions on the opcodes and the constants. Then it
compares the rows that both sides have. Each word that only one side has
counts as one. Thus the count is never 0 when the lengths are different, and
the tool prints `NOT A MATCH`. The alignment can pair two rows that look the
same but are not the same code. Check each wrong symbol against the retail
code by hand.

## Find the twin of a function

[`config/pairs.txt`](../../config/pairs.txt) pairs the functions of the US
disc with the functions of the JP disc. Only `pairs.py` writes it. Do not
edit it by hand.

```sh
python3 tools/match/pairs.py Breed_Menu
python3 tools/match/pairs.py 0x800CCD78 --image sm
python3 tools/match/pairs.py --jp 0x800CA590 --image sm
python3 tools/match/pairs.py --counts
```

An address can be inside the function. All overlays load at one address, so
give `--image` with an overlay address. A lookup needs no build.

After a change to a config or a region map, build both discs. Then run:

```sh
python3 tools/match/pairs.py --check
python3 tools/match/pairs.py --write
```

`--check` stops with exit code 1 if the file does not agree with the builds.
The tool reads `SPLIT_FIXES` from `tools/progress.py` for the library
functions.

| Evidence | Meaning |
|---|---|
| `c-file` | One C file makes the function on both discs. |
| `opcodes-exact` | All words of the two functions are the same. |
| `opcodes-masked` | All words are the same, but not the addresses in them. |
| `call` | The bodies are different. The same call goes to the two functions. |
| `order` | The bodies are almost the same, and they are at the same place between two pairs. |
| `none` | No pair. The function is on one disc only, or the evidence is weak. |

| Flag | Meaning |
|---|---|
| `size` | The two bodies do not have the same length. |
| `dup` | The body occurs more than one time. The order selects the pair. |
| `call` | A call confirms the pair. |
| `moved` | The pair is not in the same order as the other pairs. |

Where a C file has a separate JP body, the `c-file` pair is the choice of
the port, and not a result of like code.

## Rules

- Keep a draft out of `src/` until it matches. A C file that does not match
  in a segment breaks the link.
- `jpport.py syms --write` adds a name to one map only, and only if no
  map has it. If it prints `ADDR-TAKEN` or `MISMATCH`, decide by hand.
- `jpport.py syms` prints `UNPROVEN` for a new name when the body does not
  match, and `--write` then writes nothing. Such an address can be wrong.
  Make the body match first, or check the address against the retail code.
- Never write the output of `m2c.py` or `try.py` to a tracked file. It
  holds code from the disc.
