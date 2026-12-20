# r5 vs-a notes
- 800AC724 MATCHED (commit 1): goto outer loop + do{for}while(0) weight block (as sibling 800AC548), pre-loop `tbl = D_800EC7F8; t = arg0 << 16;`, index `tbl[(t >> 15) + i][j]`. Loop pass decided it.
- 800B7C54 MATCHED (commit 2): weight block do{c=0x26808080;}while(0) before z=0x3F6, tag store after; loop notes pin sched1 order; local-alloc tie gives rgb v1. gte_avsz3 added to include/gte.h.
- 800B7264 not matched (256). Leads in nearmiss/800B7264.c line 1. i1.c variant: goto loops + xy pointer.
- 800B278C not matched: 204 (first draft) -> 163 plain (k5.c) / 152 with volatile (n4.c). Keys found: s16 sc = 0x1000 at declaration (REG_EQUIV, sll/sra kept at the join); a,b s16 (copy from mflo); t s32 + tu s16 for lh/lhu pair; separate locals per loop (col2,kk,ku,a3) fix s0-s4 ranks; else-if with a = 0x1000 in two arms gives a one more ref (a before b).
