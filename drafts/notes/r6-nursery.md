# Round 6, lane nursery: Nursery_MakeDragon (US JOB/SM.X 0x800D1F18)

Size 1469 insns (0x800D1F18-0x800D360C). Retail asm copy: asm/sm_text_34800.s.
Tools: t.sh (copy scratch C, compile, compare), cc.sh, cmp.py (by name, relocs masked).

## Log
- Draft 1 (hand-written from asm + m2c): same length, 600 diffs.
- Pass ok as last arg of first func_80014A68; Menu_DrawChoices returns u8, ok s32;
  C2A=0 store in each switch arm: 35 diffs. nearmiss/800D1F18.c.

- Reuse len as the inner loop counter of the text block: 24.
- DAE0 block: unk6 store after the C/D/E chain: 16.

## Remaining groups
A. D_8010DAE0 block: s2/s3 swap (hi D_800972FC vs -0x60) + sched of addiu -0x60.
B. Name text inner loop (D_80107134): s0/s1/s3/s4/s5 assignment.
C. Two cancel blocks (D_80107150): v1/a0 swap for const 1 and hi(gNurseryBoosts).
D. INTRO block (D_8009FAB8): li v1,1 position.

## Result (matched)
- INTRO block (4 copies): D_8010D414 = 1 before D_8010D412 = 0: 13.
- OK cancel block: gNurseryBoosts[0] = 0 before D_80100BD4 = 0; BACK cancel block:
  gNurseryBoosts[0] = 0 before D_80100BD8 = 0: 0 (perm.py --move).
- make (US): all eight images OK. Commits 0bda5a9 (match), fce83c4 (breeding.md).
