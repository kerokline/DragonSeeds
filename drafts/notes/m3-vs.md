# Lane m3-vs: pointer size and addresses, JOB/VS.X

The 14 files have pointer types and seam macros. Each address below is the
same on the US and the JP disc.

## What changed

- Packet links: `setaddr(tag, link)` now takes a number. The call sites give
  `PS1_LINK(packet)`. A copy, `setaddr(p, getaddr(ot))`, stays. No file uses
  a link as an address.
- Scratchpad and file buffers: `PS1_ADDR(0x...)`.
- `800B31A0.c`: the macro `SPAD` had no use. It is gone.
- `800BF9E8.c`, `800BFFF4.c`: local prototypes have pointer parameters.
- `800C0508.c`, `800C4680.c`: the offsets in the motion data are added to a
  `u8 *`, not to an `s32`.

## A compiler lesson

`offset + (u8 *)base` gives `addu d,base,offset`: the C front end puts the
pointer first. Retail has `addu d,offset,base` when the original code added
integers.

- `(u8 *)base + (offset + K)` gives the offset first. `fold` moves the
  constant to the end. `Fighter_SetAnim` has a K of 2, so it needs no trick.
- `(u8 *)base + (offset + 4) - 4` does the same when there is no constant.
  The value does not change. `Cam_Update` has two of these, with the tag
  `REFACTOR(order)`.
- These forms did not match: a swap of the operands, `&base[offset]`, a local
  copy of the base, and a union of the offset and the pointer.

## Left for another file

`800B9308.c` (`Fx_Init`) must take `u8 *arg1`, and its prototype of
`Fx_BuildPrims` must take `u8 *arg0`. A scratch copy gives 0 on both discs.

`800B98B4.c`: the third parameter of `Lzss_Decode` is now `u8 *`. The exe function takes a pointer there, and an integer 0 has only 32 bits on a 64-bit host.

## A defect in the types: D_800C4750

`Fx_DrawShotLarge` gives `&D_800C4750` (US `0x800C4750`, JP `0x800C2878`) to
`SetTransMatrix`. That function (US `0x800345D0`) reads offsets 0x14, 0x18
and 0x1C. They are in the next object, `D_800C4760`, which has no known type.
The two objects are one `MATRIX` of 0x20 bytes. On a host the read goes past
the end of a `VECTOR`. The change is in `vs.h`, `data.c`, the JP symbol file
and the prototype in `800B4364.c`, so this lane did not make it.
