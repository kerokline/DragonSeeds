# vs-b round 5 notes

Correction (round 14, 2026-12-21): each open function of this note matched in round 14, and three causes here are wrong. `0x800B9F70`: a statement order does close case 1, the stores in field order (`r14-v6.md`). `0x800C3608`: the cause was the type `D_800C91E8[][3]`, not local-alloc and sched (`r14-v9.md`). `0x800B98B4`: the lead on the fold of `p` is closed (`r14-v5.md`).
- 800C4680 MATCHED: r3 form (e = D[a]+unk0*8) plus *e++ / *e. One more ref on e moves the e+load qty ahead in local-alloc (v0/v1 tie).
- 800BF9E8 MATCHED, no weight block: tmd += 2; f(tmd, ...) instead of f(tmd + 2, ...) in the three D_800C7970/80 calls. Adds refs to tmd (55 -> >=64, floor_log2 5 -> 6), so tmd beats the inner-loop givs (3.3) for s1. Schedule stays intact.
- 800B9F70: case 0 fixed by a function-wide s32 t used for the sum in case 0 and case 1 (multi-block pseudo stops sched1 raising loads over the D_800EF0E8 store). Case 1 left: 17.
- 800B9F70 near miss 12 (nearmiss/800B9F70.c = w/zb.c). Case 0 matches when its sum is a multi-block pseudo (t shared with case 4). Case 1: block-local u, in-place shift gives regs right; left is sched order of A790[0] load vs addu. Perm of 5 lines: no valid order better.
- 800C3608: tried 0x3F-block spellings (o1-o8, n71..n115): no gain below 49. Block-level local-alloc shift (BFC in a1, retail a0) plus sched order of the EE5B8 address vs BFC+1. Left at 49.
- 800B98B4: loop-2 forms c1-c5 (while/for/p++ placement): no gain (139). Retail keeps p = BUF in s2 unfolded, ours folds to 0x801B1004.
- Final: 2 matches committed (800C4680, 800BF9E8); last make OK for exe and all seven overlays.
- Scripts: cmp.py (ROM path points at main checkout build/us/baserom VS.X), rgn.sh ADDR file lo hi (diff count inside a retail index range), priall.py (pri.py with v0..t1 names), perm.py, dump.sh.
