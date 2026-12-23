# Lane m3-small: pointer size and addresses in CM, DM, O1, TM, VM

Both discs (US `SLUS_007.34`, JP `SLPS_015.14`). All the addresses below are
the same in the US arm and the JP arm.

## The form of the archive load loop

- Set `base` inside the loop, and put the offset in its own variable:
  `base = PS1_ADDR(0x80160000); ofs = ((s32 *)(base + 4))[i];` and then
  `Lzss_Decode(ofs + base, ...)`.
- With `base` set before the loop, GCC writes `addu a0,s3,a0`. The retail
  code has `addu a0,a0,s3`.
- `[i] + base` in one expression, with no `ofs`, gives 4 differences in each
  function that was tried (CM, both discs).
- In O1 the variable of the offset is also the counter of two other loops.
  With `i` in those loops, the registers of 15 rows change. The name is `n`.

## Not game code

- `800A8ECC.c` is LIBPRESS. It is not in the native program. No change.

## Left: the buffers of the movie player

- `800A87AC.c:26-30` writes four buffer addresses to `s32` fields.
- The fields belong to `MovieWork` (`dm.h`). Five other DM files read them,
  three of them through their own copy of the struct.
- One file alone cannot change: on a host the copies would not agree.
- A patch for `dm.h` and seven files is in `build/lanes/m3-small/movie/`. All
  functions print 0 with `try.py` and `reloc.py` on both discs.
- The patch also changes the type of the data object `gMovie`. No lane ran
  `gendata.py` or `make` with it.

## Addresses

- `0x80120000`, `0x80120004`: the unpacked file or picture.
- `0x80160000`: the archive that `File_Load` reads.
- `0x8012F800` (0x65A00 bytes): the work area of the movie player.
  `0x80185200` in it is the stream ring.

## Prototypes

- The third parameter of `Lzss_Decode` is `u8 *` in the eight files that call
  it: the exe uses it as the address of a stop flag. All calls pass 0.
