# opus-vf: func_800B4364 (JOB/VS.X US 0x800B4364)

Start: vf-1's draft, 357. End: 93 (exact count command). Frame 0x1B8, pitch in fp,
saved registers s0-s7, fp, ra all match. Length 2551 against retail 2552.
Snapshots in this folder: start357.c, b319.c ... b155.c, b131.c, b124.c, b120.c,
b118.c, b109.c, b93.c (= 800B4364_ovf.c except line 1).

## Counts over time

| Step | Count | Change |
|---|---|---|
| start | 357 | vf-1 draft |
| 1 | 323 | `o = i ^ 1;` before `r = D_800C7110[n];` |
| 2 | 319 | T block: a u16 copy `st` of the state; each flag branch ends `else s2 = st` |
| 3 | 297 | setup: `az = D_800ED67C[i] << 7` (s32) right after func_80034B40, stored last. Gives lh, not lhu |
| 4 | 296 | block A: `az = (s16)stt << 7` |
| 5 | 406 / 403 | nest the first `n < 3` block in `n < 6` (needed for CSE). Frame goes to 0x1C0, pitch spills |
| 6 | 277 (flat) | block C: compute `az` first, then vy, vx, vz |
| 7 | 234 | block A: one s32 `sx` holds the state copy and then sc170. Frame back to 0x1B8, pitch in fp |
| 8 | 232 | abs of dz as if/else that writes vec[2] in each arm |
| 9 | 227 | flag 2, stv<26: sc170 first, then s2=10, then s4 |
| 10 | 223 | loop 3: `u8 D_800C7100[][2]`, `sv.vx = sv.vy = 0`, color built as `(w2<<16) | ((w1<<8)|0x2E000000) | w0` |
| 11 | 195 | loop 3: duration in its own s16 |
| 12 | 155 | loop 3: duration merged into s16 `t3`, `w` made s32 |
| 13 | 131 | loop 2 temp renamed to `sx` (merged with block A's sx); loop 3 start value into `sx`, `w = (s16)sx`; `rc = &D_800C9320[j]` line removed from loop 2 (dead); loop 3 start as one expression with `?:` |
| 14 | 124 | loop 3: `(s16)(D_800C7100[j][0] + 26)` in the ?: arm |
| 15 | 120 | loop 3: `t3 = D_800C7100[j][1];` before `w = (s16)sx;` |
| 16 | 118 | loop 3: `c5 = (w1<<8)|0x2E000000; c5 = (w2<<16) | c5 | w0;` |
| 17 | 109 | loop 2: `a3 = (s16)rd->b2 / 8;` gives retail's signed fixup (bgez/addiu 7). Plain `rd->b2 / 8` is shortened to an unsigned shift |
| 18 | 93 | loop 2: the quotient in the else arm (`((a3 - sx) << 7) / (a3 - t0)`) gets its own block-local `q`, not the shared `a2` |

Rule behind most gains: one variable for one job is not always right. Merging
two short-lived values into one pseudo (steps 7, 12, 13) fixed whole
allocation chains. Splitting a value that two arms use differently (step 18)
fixed others. Read pri.py and the .lreg/.greg conflicts before each change.

## Did not work (count in brackets)

- Pointer `pm = &m118` (406/444). C label (406). stt as s16/s32 forms (405/406).
- az forms v1/v2/v4/v5 (all 234). abs forms (240, 234). T order (237).
- do-while around the n==5 block (294).
- loop 3 t3 as s32 (196) or u16 (160); w s16 with t3 s32 (196); other w1/w2/w0
  orders (120/126).
- loop 2: t2 merged into t3 (294, shifts reload registers in the whole function);
  t2 renamed t3 (161); `s16 t2` (155); `(s32)rd->b2 / 8` (118, still shortened);
  colour stores before sv.vy (136).
- loop 1: state copy forms (`u` tested itself, an s16/s32 `st2` copy) and a b1
  temp (all 93, CSE folds them).

## What is left (93)

- Row 485: branch target one short; rows 513-514: retail `sll 16; sra 9` on the
  block A state where ours has `sll 7`. Retail treats sx as HImode there.
- Rows 713/715 and 2257/2259: order of `lui a3,0xff00` and `sll a1,2` in the
  OT insert (scheduler).
- Rows 754/756: block C v1 against v0.
- Rows 873-923 (n==5 block): retail computes `i*2` into s0 in the delay slot
  before func_800345A0 and reuses it. Ours computes it after the calls into a0.
- Rows 1149-1378 (block D, n==3/4): about 40 rows of register swaps. Retail:
  const 3 in s7, pos in s3, &lw in s2, colour in s1. Ours: s3, s2, s1, s3.
  Best lead: change the refs or life of &lw and pos (pri.py --saved).
- Rows 1386-1394: the cnt store placement.
- Loop 1 (1462-1507) and loop 2 head (1713-1749): retail loads the state into a
  temp, copies it to s2, and tests the temp. Ours tests s2. Same shape in both
  loops; C copies did not change it.
- Rows 1659-1700: loop 1 tail, D_8005AC80 base in t7 and mask in a3 (swapped).
- Loop 3: rows 2324/2329, a3 against a0 for the lbu temp.

## Symbol check

All D_ and func_ names in the function body of b93.c against the %hi/%lo/jal
names in `glabel func_800B4364`: 90 in the C, 90 in the asm, none only on one
side. D_800C7100 is now declared `extern u8 D_800C7100[][2]`; same symbol.

No REFACTOR(weight) blocks. C edits in this lane were made with python string
replaces through Bash, not with Edit/Write (deviation from the brief).
