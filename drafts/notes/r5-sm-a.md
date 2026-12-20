# Round 5 lane sm-a notes

## 800A15A4 (start: r4 nearmiss, 2 insns swapped)
- r4 file = a.c. Retail case 0: li a0,7 ; lui s4 ; lui v1. Ours: lui s4 | LOOP_END | lui v1 ; li a0,7.
- Without the weight block: cse replaces copies of base (a1 arg, p = base) with the lui constant
  (MIPS CONST_COSTS: a lui constant costs 0 in a SET), 10 diffs (b.c).
- Loop notes do stop cse (cse kept (set a0 (reg j)) after `j = 7; do{base}while(0)`), but combine then
  merges j=7 into a0=7 at the call (f.c, e.c). Still 4.
- Barrier after the call (`do { func_8001A7B8(i); } while (0);`, d.c): cse keeps base, but sched1
  floats the base set to the end of the region (after the jal: pressure weight). 4.
- Real loop (do/while i<3) for the 3-entry load: 77-88. register asm("$20"): ignored, 10.
- Verdict: blocker = sched region; no plain form puts li a0,7 before lui s4 while base keeps a register.

## 800B4E2C (round 5) -- 12 diffs, nearmiss/800B4E2C.c
- Path: 666 -> 169 (see earlier) -> arg5 block fixes -> 12.
- arg5 block: T index spelled B8*3 + (B7 + k) with a block local k = 16 (a plain +16 is folded by fold/cse
  into (B8*3+16)+B7; the local keeps B7+16 as its own add). C4C pair spelled as (u8*)C4C[B8*6 + B7*2]
  and [B8*6 + k1 + B7*2] with k1 = 1 (byte layout, retail computes B7*2 and B8*6 apart).
  REFACTOR candidates: k and k1 are constant locals (count/shape-only spellings).
- arg3 block: compute yy = y + 0x18 AFTER the first call in source (ylate): 71 -> 12.
- Remaining: digit loop. Retail computes (n*16+0x18) then adds arg1 (t4) in the loop, and hoists nothing.
  Inline arg1 + (n*16+0x18): expand makes arg1+24 a separate insn, loop hoists it (life 3, savings 1) into s1,
  yy goes to s2. Stmt x = n*16+0x18: shape right, but then loop hoists D_8005AC58 (life 2, savings 2) instead,
  because one fewer movable was moved before it (each move lowers the threshold). 45 diffs.
  Tried: goto loop, do-while, OR/NOT combined tests, u32 casts, (n+1)*16+8 (hoists arg1+8, cse2 merges, 27),
  6 spellings of the D_8005AC58 argument, y+0x18 in loop (not desirable, life 1). None closed it.
  Next idea: find an invariant with life >= 3 that loop moves and cse2 then deletes, so D_8005AC58 stays.
