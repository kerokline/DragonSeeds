# JP round 5 lane (worktree agent-afa851c609274c261, branch match/jp-r5)
Tools: t.sh OVL FILE JPADDR SIZE (compile JP + compare), port.sh OVL US JPADDR SIZE (seg+syms), full.sh (both builds)
Done+committed: VS 800AC724->800AA584 (logic), 800B7C54->800B60D0 (logic), 800BF9E8->800BDD78 (same), 800C4680->800BF990 (same)
Next: CM 8009F43C->8009D840 (8 diffs, 3F0), SM 800BCF50->800BAE08 (11B0), 800C9A44->800C7304 (620), 800CC338->800C9B7C (50C)
SM 800C9A44 800CC338 done
CM 8009F43C done (record struct). Next SM 800BCF50 -> 800BAE08 size 11B0 (older JP screen)
SM 800BCF50 -> JP 800BAE08 (11B0): OPEN, 2 diffs. File open/800BCF50.c (whole JP body under VERSION_JP).
  Left: retail schedules `lw t0,0x40(sp)` (reload of arg2) before `addiu s2,0x54` (kx init) at JP 0x800BB824; ours after.
  Found: index needs `((n = D[1]*5) + D[3]*45) * 2 + D[0]`; j loop `for (j = 0, w = 0x1000, ky = 0x7E; j < 4; ky += 14, j++)` with w for the 0x1000 args of the two B834 calls (gives s7=0x1000, s6=ky).
SM 800C1D68 (round-4 open, 1 diff): volatile read `*(volatile s16 *)&D_8010D29C` at the first test (line 222) stops the jump threading, but then the load is lhu where retail has lh (still 1 diff). Not landed.
