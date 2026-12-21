# Round 10, lane jp (JP disc, 2026-12-21)

Counts from `tools/match/try.py --version jp --aligned -q`.

## MuscleTraining_Run, US 0x800D71EC, JP 0x800D448C: ported

- Twin: `twins.py --c src/job/sm/800D71EC.c --version jp` gave JP
  0x800D448C (0.913; JP 1245 insns, ours 1410). It calls the same
  functions in the same order in each state and has the same four jump
  tables (11, 5, 5 and 31 entries; the unk14 table has the same 16 cases).
- The US C at JP: 341. JP is an older screen, so the whole JP body is
  under `#ifdef VERSION_JP`, with the US body under `#else`:
  - no `gPadPaused` tests (US-only Pad_DisconnectPause),
  - no init of D_8010DB70 and D_8010DB20 in the enter block; the second
    test of the enter flag is outside the block and reads `D_8008A77A`,
  - no skip button (`gPadPressed & 0x80` with D_8010D144), no
    `func_800BFB7C(4)` calls, no cursor glyph loop (`unk18 & 8`),
  - `func_800D90E4` in state 0 on `(gDlgTextState[4] >= 2 && unk18 >=
    0x2C) || gDlgTextState[6]`; state 4 calls `func_800D90E4` each frame
    and `func_800D9168` on `(gDlgTextState[4] > 0 && unk20 >= 0x1C) ||
    gDlgTextState[6]`,
  - state 9: each result text is followed by `func_800BFAE4(0)`,
  - pad masks: US 0x40 -> 0x20, US 0x10 -> 0x40, US 0x80 -> 0x20 in
    state 3 and 0x60 in states 5-9; US 0x20 -> 0x20,
  - the save struct: 0x310, 0x328, 0x329, 0x342 (US 0x320, 0x348,
    0x349, 0x362).
- First JP body written from the retail code: 0. No weight block.
- Rodata: the four jump tables at file 0x2F4C-0x3028
  (`[0x2F4C, .rodata, 800D71EC]`). `jpport.py seg` refused after
  `rodata` (the name is in the file), so the c segment was added by hand.
- New JP names from the relocations: 24 data objects,
  MuscleGame_Init 0x800D670C, MuscleGame_ResetRound 0x800D6394,
  func_800D9EA4 0x800D6F38.

## SpecialTraining_Run, US 0x800DB6F4, JP 0x800D876C: ported

- Twin: `twins.py --c src/job/sm/800DB6F4.c --version jp` gave JP
  0x800D876C (0.963; JP 1252 insns, ours 1310). Same calls in each state,
  same two jump tables (10 and 12 entries) after the 8-byte object
  D_8009FD74 (JP 0x8009EB60), as on US.
- The US C at JP: 138. Small conditionals, no whole JP body:
  - `ST_UNPAUSED`: `gPadPaused == 0` on US, 1 on JP (8 places),
  - `ST_PAD_START` 0x40/0x20 (state 0), `ST_PAD_PICK` 0x40/0x10 (the 12
    keypad cases of state 2), `ST_PAD_NEXT` 0x80/0x60 (states 6-8),
  - `ST_HELP_WAIT` 0x17/0xA (state 0),
  - state 2 tail: JP does not count unk20 and tests
    `gDlgTextState[4] > 0 || gDlgTextState[6]`,
  - state 3: JP calls `func_80051548` with two arguments (the JP exe
    function reads its own counter; see src/main/80051548.c),
  - the save struct: 0x310, 0x328, 0x329, 0x346.
- Count 0 at once. US still 0. No weight block.
- Rodata: `[0x3030, .rodata, 800DB6F4]` (the two tables up to 0x3088).
  The 8 bytes at 0x3028 stay asm (`sm_rodata_3028`).
- New JP names: 22 data objects, SpecialGame_Init 0x800D7EE0.
- The splat message "Unable to determine a segment for the following
  user-declared symbols" shows on the JOB/SM.X split. It lists exe
  names only (func_80017054, D_8008AA99 and others), none that this lane
  added. It does not stop the build. Not checked on the commit before
  this lane.

## func_800BA3B4 (battle phase 3), US 0x800BA3B4, JP 0x800B84B0: ported

- Twin: `twins.py --c src/job/vs/800BA3B4.c --version jp` gave JP
  0x800B84B0 (0.889; JP 793 insns, ours 732). It reads the same command
  state (D_800EDB90, D_800EDB68), calls the twin of func_800BAF20
  (JP 0x800B9114) in the same loop, and writes the same log rows
  (D_800EDC08 at JP 0x800EB140).
- The US C at JP: 313. JP is an older phase, so the JP body is under
  `#ifdef VERSION_JP`, with the US body under `#else`:
  - one key table for both players (`D_800C7EC0[0][i]`; JP has one row
    of 8 at 0x800C5FD4), where US picks a row for each pad,
  - the pad word for the skip test: gPadPressed, masked by the mode
    (D_80084342 0 or 1: low half; 3: none); no D_8008D610[19] stores,
  - bit 4 of D_800EDC00 toggles on 0x01000100 and draws a help panel:
    func_8001AF50 frame, func_80035360 with D_800931F8 (JP 0x80098FF8),
    and a rectangle from a JP-only table D_8009C744_jp (rows of 12, index
    D_800EDBF0),
  - the arrow sprites use fixed places (no px/py from D_8009E33C).
- Forms that closed it (first JP body 107, then):
  - store order of the two fixed sprites: 107 -> 93,
  - the help panel rectangle read into block locals first, then stored:
    93 -> 54 (retail loads all six fields before the first store),
  - init: `D_8008D610[1]` first: 54 -> 31,
  - hp2 written as `j` (no hp2 local): 31 -> 20 (the D_800EE0C0 high
    part then goes to a1 and reorg puts it in the delay slot),
  - loop 1 tests `(u16)gPadPressed` directly: 20 -> 10; then a block
    local `s32 key` for the masked pad word in each pad loop: 10 -> 2 ->
    0. With `key` the constant 1 of loop 2 is hoisted (loop dump: it was
    "not desirable" after 6 move groups).
- No weight block. US still 0.
- New JP names: D_8009C744_jp (JP-only), 12 US names, func_800BA3B4,
  func_800BAF20 (JP 0x800B9114).

## func_800C276C (US JOB/VS.X 0x800C276C) -> JP 0x800C0BA8: OPEN

- Twin: twins.py 0.905; the JP map already names it func_800C276C. JP 651 insns, US C at JP 645-691.
- JP calls func_80037168 where US calls func_80038B70; GTE tables D_800EC228/D_800EC248/D_800ECE50 are the twins of US D_800EE640/D_800EE660/D_800EF0F8 (mapped names already resolve).
- Case 2 on JP adds 0x8000 to D_8008D610[13] with no condition (no D_800F0518 / D_800EDC00 test): 311 -> 271.
- Strip loop: retail strength-reduces row pointers. Outer j loop keeps &EE660[1], &EE660[0] and j*0x58 in stack slots 0xD0/0xD4/0xD8 (each += 0x58); inner i loop has s5/s6 = row + i*4, and i*4 in 0xCC (+= 8).
  Row-pointer bivs `r1 = D_800EE660[1]; r0 = D_800EE660[0]; for (j...; r1 += 22, j++, r0 += 22)` give 289 (loose 131).
- Rest is register allocation: frame 0x110 vs 0x118, j in s8 vs t1, a3 vs t4 for the POLY pointer, s3 = sp+0x60 / s2 = sp+0x68 held in registers.
- Draft: drafts/jp/vs/800C276C.c. No tracked file was changed for this port. The rodata initializer is at JP 0x8009CA78 (file 0xF40, inside vs_rodata_DB0) and needs a .rodata split when the C goes in.
