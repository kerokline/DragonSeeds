# Round 5 lane sm-b notes

Correction (round 14, 2026-12-21): `0x800CCD78`, `0x800C4228` and `0x800CAC94` matched in round 14. `0x800CCD78`: the pass that deletes the use is jump2, and the form is two dead tests with no loop (`r14-s4.md`). `0x800C4228`: the hoist level was not the cause (`r14-s2.md`).
- 800CC338 MATCHED (commit 362299f): k set once in the first if body, used later: REG_EQUIV const reloaded as lui v1; addu. cse cannot fold to subu since k value unknown in the use EBB. UB on the other path (native note).
- 800BCF50 MATCHED: ky = j*16 - j*2 + 0x86 in the outer body (giv init after the hoisted invariants). Plain j*14 makes a j*8 giv that combines with the table index.
- 800CCD78 NOT matched: 4 aligned. Dead p = &D_80092170 in else-if block must survive flow, then its use vanish (combine/reload). Forms in cd7/.
- 800C4228 NOT matched: 77 aligned (h4). Loop-hoist level of &D_8010DAE0. See nearmiss.
- 800BE048 NOT matched (56 base). k_a.c (loop-1 counter = a) fixes blez a3 / t4 load but k goes t0; retail k=a1, arg1 copy in t2: global.c regs_someone_prefers excludes a1 for k since arg1 prefers a1. Variants be0/k_*.c.
- 800C9A44 MATCHED (f4805b6): sibling of 800C3144. Separate extern D_8010D366 (own %hi), block-local s32 t = i - 7 and (t = i - 4) / (t = k*39 - 0x37) assignment-in-expression stop fold reassociation; compare swapped unk348 <= D_8010D34C.
- 800C4228: loop.c dump: inner loop (53 insns) moves F6E2C, F8750, (s16)i, i*16+0x28; &D_8010DAE0 (life 2, savings 2) not desirable; retail moves it to the inner preheader only. Index spellings i1-i4 do not change the count.
- 800BC434, 800CAC94, 800CFCA4: not tried this round (time). 800CFCA4 is 1330 insns with many calls.
