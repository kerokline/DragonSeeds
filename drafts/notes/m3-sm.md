# M3 lane sm: pointer size and addresses

17 files of `src/job/sm/`. All addresses below are the same on US and JP.

## Results

- `0x80160000` (loaded file), `0x80160004` (its first offset word),
  `0x80120000` (unpacked picture) and `0x80120004` (the same, after the TIM
  id) are load buffers. They are above the end of JOB/SM.X. They now go
  through `PS1_ADDR`.
- `Lzss_Decode` has a pointer as its third argument: the address of a stop
  flag. 0 means no flag. The SM prototypes now say `void *stop`.
- `(s32)org + 0x10` in an `AddPrim` call is `org + 4`: `GsOT_TAG` has 4 bytes.
- `800ADDCC.c`, US arm: not solved. See below.

## What gave the match

- GCC puts the pointer first in `integer + pointer`. Retail has
  `addu a0, offset, base`. Set `base = PS1_ADDR(...)` in the loop body, not
  before the loop. The cse pass then knows that base is a constant and puts
  it second. The loop pass moves the set out of the loop.
- The archive loop (`matching.md`, "The archive load loop"): a pointer
  `src` that is set one time changes the order of the `lw` and the `lui`.
  Use one `s32 ofs` for the load in both loops of the function. Two sets
  give the retail order. `dst` can be a `u8 *`.
- `800A15A4.c`, US: a plain `for` with array indexes and the set of base in
  the body matches. Two weight blocks and the goto loop are gone.
- `800CCD78.c`: the dead test `p != (Unk24 *)-1` is now `p != &gSprites[1]`.
- `800A6804.c`, JP: a `u8 *e` replaces the integer `v` for the row address.
- `800ADDCC.c`, JP: `u8 (*t2)[4]` and `t2[k]` match.

## Not solved

`800ADDCC.c`, US arm, five casts. Retail adds the table address second in
three `addu` instructions. The tables are set before a goto loop, so cse does not know
them as constants. A pointer always goes first: 3 rows differ. About 50
forms: real loops, `t2[k]`, pointer to array, one row pointer, direct arrays.
Proposal: a pointer-size integer type in a shared header, `s32` on PS1 and
`intptr_t` on a host, for `t1` and `t2`. With `typedef s32` it matches.

## Checks

- `try.py` and `reloc.py`: 0 for the 17 files, US and JP. No full build.
- clang for x86-64 (Linux and Windows): the only pointer casts left are the
  five in `800ADDCC.c`, US arm.
- Spike rows: US 127 before, 65 after. JP 128 before, 60 after. 60 rows on
  each disc are the arguments of `PS1_ADDR`, which the tool still counts.
- End of SM.X: US `0x8010DFF0`, JP `0x800FC7B0` (program headers).
