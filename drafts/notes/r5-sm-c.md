# Round 5 lane sm-c notes

Correction (round 14, 2026-12-21): `0x800D9344` and `0x800D6158` matched in round 14. `0x800D9344`: a source order does give the place of the load, with the OR as two statements (`r14-s7.md`). `0x800D6158`: the colour array and the coordinates had the wrong form, not only the `j` set (`r14-s6.md`).

## 0x800D9344 (7, unchanged; ~35 min)
- Store order in retail DDF0 block is C,4,6,10,12,1E,1C (r4 file has 6/4 and 1C/1E swapped; swapping to retail order gives 9).
- sched2 deps: after reload the flag lw (insn 170) depends on ALL earlier stores (conservative alias on hard regs).
  sched1 (pseudos) gives it no memory deps. So sched1 places the lw, sched2 freezes its order vs stores.
- sched1 places the lw right after the last store before it in LUID order (queue release, prio 7f000001).
- Tried: scalar spelling *(s32 *)D_8010DDF0 |= (7, other place), all 81 scalar/struct combos for 4 flag updates (best 7),
  separate read t = unk0 (9), 1E/1C after |= (9), hill.py single moves over lines 30-60 dist 10 (no gain).
- Blocker: retail needs lw after sh 0x12 and li t4 0x1E7 between lw and sh 1E; no source order gives it.

## 0x800D9680 / 0x800DAE4C / 0x800D9EA4 (store sequences, ~1 h)
- Draft of D9680 in nearmiss/800D9680.c (retail store order; 501 position diffs, not aligned).
- The flag ORs: retail does ori 0x40 then or with constants held in t-regs (0x1000000, 0x8000000,
  0x40000000). Literal constants fold into one lui/ori. Locals give separate ors, but a local set at
  the top lives across the calls (s-reg). No form tried gave the retail head.
- The shared loop (D_8010DF60[0..1]) is the real blocker. Retail hoists only the base, 0x2C0 and the
  two flag constants; 0x1F0, 0x100, 0xF0, -0x78 stay in the loop, and 0xF0/-0x78 sit in s-regs
  (s4/s3 in DAE4C, t8/s2 in D9680) and are reused after the loop and after calls (CSE link).
  - do/for/while/for(;;)+break: loop.c hoists all life-1 constants, CSE does not link post-loop uses.
  - goto loop: CSE links (s-regs used) but nothing is hoisted.
  - in-loop locals w=0xF0, h=-0x78 used after the loop: still hoisted (loop.c moves them).
  Open: what makes 0xF0/-0x78 unmovable but CSE-linked, while 0x2C0 and flags still move.
- Tools: adiff.py (difflib-aligned diff; noisy), w2/fl.py (flag-form runner), w3/ loop tests.
