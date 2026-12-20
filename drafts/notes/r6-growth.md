# Round 6, lane growth: Dragon_ApplyGrowth (US JOB/SM.X 0x800BE048)

Start: round-5 near miss, 56 aligned (sdiff.py).
- v1.c: case 2 reads record 0x2C into k (the loop counter), and passes k to the debug print.
  k gets a copy preference for a1 and takes it before arg1. 56 -> 37.
- v2.c: the end block (unk64/unk62) uses a new local w, not v. v (160 refs) no longer
  conflicts with the end-region record pointer; pointer a2, w a1. 37 -> 5.
- x4.c: s32 save = arg1 at the top, all D_80084350[arg1] as D_80084350[save]. 5 -> 0.
  (The plain copy works now that k no longer fights arg1 for a1.)
- Tried and worse: weight blocks around loop 2 or loop 1 (39-41), arg1 as s16/u16/s8/u8 (36-40),
  copy in a weight block (18 or 5).
Rodata split: [0x9B0, .rodata, 800BE048], [0x9C4, rodata, sm_rodata_9C4]. Segment [0x20930, c, 800BE048].
MATCHED: commit 2248122 (make US: 8 x OK). Docs commit follows.
