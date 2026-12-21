# opus-vr notes: func_800B31A0 (US, JOB/VS.X 0x800B31A0)

Draft: build/scratch/r11/opus-vr/800B31A0_opus.c. Retail is 1,137 instructions.
Start: 534 aligned, 245 loose (copy of vr-2). Final: 377 aligned, 219 loose.
Snapshot bodies: body_509.c, body_384.c, body_379.c, body_377.c (= final).
Helpers: go.sh (joins hdr.c and a body, counts), sec.sh (counts per part),
rows.sh (prints the aligned rows of a retail index range).

## Symbol check

- The vr-2 draft had a wrong symbol. The first spawn loop wrote
  `D_800C9300`. Retail writes `D_800C92E0` there (0x800B3388, `a3`).
  try.py masks relocations, so the count did not show it. Fixed.
- The ring end vertices now use the retail symbols `D_800C93D8` and
  `D_800C93D0`, not `D_800C9368[14]` and `[13]`.
- The set of D_ and func_ names in the function body is now the same as
  the set of %hi/%lo/jal names in the asm (34 names, the function
  included).

## Steps that moved the count

1. 534 -> 706 -> 509. New locals: `z`, `sz0`, `sz1` as three scalars (vr-3
   form: slots 0x60, 0x64, 0x68), then `u16 len`, `s16 idx`, `s16 base`.
   In loop 1 `t` is an `s32` from `(u16)D_800ECF78[arg0] - e->unk0`, the
   tests use `(s16)t`, `d = t` comes after the first call, `s16 w =
   e->unk4` is read early, and `w / 8` stays in the two `vec` lines (retail
   divides after the sine call). The 706 step used one `s16 d` for all; it
   was worse. Measured: `len` is now spilled to 0x70 (retail 0x70), `idx`
   0x78, `base` 0x80, as in retail. Frame 0xB0 -> 0xB8.
   Reason: one more pseudo (`w`) lives across the second call, so `len`
   loses its register. Spill slots follow the declaration order.
2. 509 -> 384. A local `s32 *scr = (s32 *)0x1F800000` set once at the top,
   used for every scratch access, and `ot = &D_8005AC80[D_800972FC]` before
   the ordering-table loop of loop 1. Prediction: retail reaches the
   scratchpad through reload regs (`lui t6,0x1F80; addu`) and writes
   `scr[6]` as a constant address (`lui at; sw 0x18(at)`). That is a pseudo
   with a REG_EQUIV constant that gets no hard register, so reload puts the
   constant in each use. A macro or a CSE'd constant gives a register
   instead. Retail also builds the full `ot` address before the loop.
   The ring loop part (retail 300 to 420) went from 30 to 18.
3. 384 -> 383. `tz = z;` then `*sp += tz; if (i) sp[-1] += tz;`: one load
   of `z` for both adds, as retail. The ring loop now differs only in two
   load orders and one `addu` operand order.
4. 383 -> 379. `u3 = e->unk3` read before the fade if-chain (retail loads
   `lbu a2,3(v0)` in the first block, before the branch).
5. 379 -> 377. `D_800ED028.vz = 0` before `.vx = 0` in loop 1 (retail
   stores 4(a0) first there; loop 2 keeps vx first, as retail).

## Tried, not kept

- `obj` before `idx`, or `q` last, at the top: no change (509).
- Loop 2 timer as `(u16)` read, or through `t` (two forms): 509 and 515.
- `*sp += (tz = z)`: 383, no change.
- The fade value as an `s32 ai`, then `a = ai`: 399 aligned (loose 216).

## What is left

- Frame 0xB8, retail 0xC0. Retail hoists `arg0*2` (the timer index) out
  of both main loops and spills it (0x88 in loop 1, 0x90 in loop 2). Ours
  hoists only `arg0*8`. The loop dump gives the reason: the shift insn has
  life 2 or 3 and savings 2, so `threshold * savings * life` is below the
  loop insn count (loop.c `move_movables`, "not desirable"). The `arg0*8`
  shift has life 12 (three uses) and moves. From the two results the
  threshold is about 10 to 36, so loop 2 needs a life of 4 or more, and
  loop 1 about 8. I found no C form that gives the timer shift a longer
  life without a new load. Best lead: a second use of `arg0 * 2` in the
  same block (another `s16 [arg0]` array, or a form of the timer access
  where the shift is emitted before the base address).
- Loop 1 registers: retail e2 = s2 and (s16)d = s1 (shared with `i`);
  ours swap them. The fade value `a` is in v0 in retail (sign extension
  at the join into a0); ours keeps it in a1 and extends after.
- The prologue: retail clobbers a0 with `arg0*2`, so `obj` reloads arg0
  into t5. Ours keeps arg0 in a0. Probably the same allocation shift.
- Loop 1 ordering-table loop: ours hoists the two mask constants
  (0xFF000000, 0x00FFFFFF) out of the loop; retail loads them in the if
  block. Not understood.
- Reload registers: retail uses t5 to t8 for the matrix copy, ours t6 to
  t9 (part 165 to 300). It may follow from the hoisting above.
- Sections at the end (aligned, --range): 0:165=46, 165:300=111,
  300:420=19, 420:602=48, 602:695=7, 695:945=81, 945:1137=65.

No weight block and no volatile in the draft. No tracked file changed.
