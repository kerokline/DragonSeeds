# Round 5 lane exe notes (US)

Correction (round 14, 2026-12-21): each open function of this note matched in round 14. `0x80018218`: an insn before the store also keeps the arm out of the cross-jump, not only a non-zero source (`r14-x4.md`). `0x80019130`: a `static inline` helper is a part of the form that matches (`r14-x5.md`).

Baseline make OK (8/8). Tools in ~/ds-r5/exe: cmp.py (-m masks D_ names, -v, -s), perm.py (base ADDR start count), forms.py (base ADDR variants.py; V dict of replacement lists), dump.sh.

## 8001365C (2)
sched1 (old sched.c, backward list scheduler): a lui (HIGH) gets priority 0x7f000001 once all its consumers are scheduled, so it lands right before its first consumer. sched2 then ties both luis at priority 1; the larger LUID is placed later. So the lui order = order of the first consumers in the sched1 output = source order of the first store of each symbol. A D_8008A828 store before D_8008A830[0] = h flips the luis but changes local alloc (t0/a2, v0/v1): 15+ diffs. Permutations of lines 49-58: none better than 2.
The .sched/.sched2 dumps print "ready list at T-n" and each insn's priority.

## 80018218 (14 -> 2 real)
jump2 cross-jump rules (gcc 2.95 jump.c, same design as 2.8.1 by measurement): unconditional jump: (1) code before its own label, min 1; (2) other jumps to the same label through jump_chain, min 2, only if the label uid < max_uid (a label made in this pass is not followed); a CODE_LABEL in stream 1 lowers min by 1; stream 2 skips labels.
Fix for the four BAA8 bodies: default case gets its own `state = 0; break;` and case 0x31 is a separate case (before 0x40). Left: case 0x70 else block (`state = 0`, label-preceded, min 1) is merged into the case 0x10 copy. Tried: return ret/return 0, goto, other store spellings (only a non-zero source stays apart).

## 800187F4 (12 masked)
Retail third call has an extra `move a0,s0` and `addu a0,v0,a0`. Inline helper forms: no change.

## 8001B06C (later)
- Header words as raw constants `*(s32 *)0x80160004` (not D_ symbols): same bytes as retail lui/lw of D_8016000x, and n = `n = 0x80160000; n = *(s32 *)n;` keeps n load late. k8.c = 18 masked (6 of them symbol-vs-constant text only).
- p/n swap is global-alloc priority: n 0.732 (10 refs/41) > p 0.436 (8/55). Only deep weight on p fixes it. t6 (6-deep do-while(0) on `n0 = *p` in the if) = 9 masked = 3 real insns: the if-block lw a0 now scheduled first (separate insn, lower LUID). Loop weights (lp3) fix alloc but move n-- out of the first call block (loop.c no longer treats the loop as simple).
- Base-variable forms (u8 *base) worse (25-27).

## 800187F4 (later)
- Cause found: cse fold_rtx swaps (plus base word) to (plus word base) because base has a constant equivalence; then local-alloc ties the dying word to a0. Retail keeps word in v0, so in retail the first operand is not tied: base is not a known constant to cse, or the plus is (plus base word). A local `u8 *base = 0x80160000` does not stop the swap (12, unchanged). Third call retail `move a0,s0; addu a0,v0,a0` = a dying copy of base tied to a0.
