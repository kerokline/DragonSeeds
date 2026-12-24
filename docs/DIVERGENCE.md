# Divergence ledger

Each place where the native build does not do what the retail game does on a
PS1. [`PLAN.md`](PLAN.md) (section 1) has the rule: a difference is permitted
only with an entry here. Add the entry in the same pull request as the change.

An entry gives the place, the disc, what the PS1 does, what the host does, the
effect on play, and the evidence. If the effect is not measured, the entry
says so.

The matching C does not change: `make` gives the retail bytes for all 8 images
of each disc with each change below ([`native-plan.md`](native-plan.md)).

## 1. Differences in behavior

| Place | Disc | On the PS1 | On the host | Effect on play |
|---|---|---|---|---|
| The time of game code and loads | US, JP | Game code and disc reads take time, so a pass can come later. | They take less time, so more passes fit in the same number of frames. The full prologue has 32 more passes. | The title comes later than in the emulator by 32 passes, and its glow has another phase. Measured against PCSX-Redux, not a PS1 (`native-plan.md`, "The CD audio, and the prologue"). |
| `Nursery_MakeDragon` (`src/job/sm/800D1F18.c`), US `0x800D1F18` | US, JP | The function writes nine values to `float v[8]`. The ninth goes over the saved `$s0`, so the caller gets a changed `$s0`. | The array has nine entries (`STAT_SLOTS`), so nothing else changes. | **Not measured.** Nobody examined what the caller does with `$s0` after the call. |
| Effect 3 of `0x8009FCE0` (`src/job/vs/8009FCE0.c`) | US, JP | A dead point has the number -1, and the code still moves it with the entry -1 of `D_800C6944`. That is a word of the object before it. | Another object is there, so the dead point moves in another way (`D_800ECBD8`, `D_800ECCA0`, `D_800ECD68`). | None. The code does not draw a dead point, and it sets the place again before the point lives again (read in the C). Measured against PCSX-Redux (`native-plan.md`, "The compare of the game objects"). |
| `GsSortObject4` (`native/platform/libgs_3d.c`) | US, JP | The library also writes numbers of its own to the scratchpad. | The native function does not write them. | None seen in the recorded runs. No search for a reader of these numbers is recorded. |

## 2. Defects of the retail C that the host form avoids

The PS1 result is defined by its compiler or its memory layout. The host form
gives that same result, so play does not change.

| Place | Disc | The defect | The host form |
|---|---|---|---|
| `Reception_Menu` (`src/job/sm/800CC338.c`) | US | It reads the local `k` with no value. The US compiler loads the constant at the use. | `k` gets `0x80000000` first. |
| `gNurseryBoosts` (`src/job/sm/sm.h`) | US, JP | Two objects are read as one array, and the loop reads entry 2 before it tests the limit. | One array of three entries, `gNurseryBoostsHost`. |
| `STATUS_LABEL_JP` (`src/job/sm/sm.h`), used in `800A1E58.c` and `800B816C.c` | JP | `D_800E0350_jp[2]` is read as 6 entries, into the next object, `D_800E0354_jp`. | The macro selects the correct object. GCC puts 4 bytes between the two (`nm`, 2026-12-24). |
| `Tournament_Run` (`WDC_WEIGHT_SPREAD`, `src/job/sm/sm.h`) | US, JP | The WDC bout of state 30 reads row 5 of `gTournamentStatSpread`, which has 4 rows. The number is a part of the weight of the opponent. | The macro reads the same two bytes of `D_800F1334`, the object after the table. |
| `Wager_Run` (`WAGER_LOST_SPRITE`, `src/job/sm/sm.h`) | US, JP | It writes two colors of `gSprites[13]` to `[15]`, and the array has 10 entries. The bytes go into `gCardFileInfo` (`0x800922F0`), the list of the card files (US), or `D_80088500`, the table of contents of the disc (JP). | The macro writes the same bytes of the same object. |
| `Battle_EndTwoPlayerWin` (`END_FX_SEQ`, `src/job/vs/vs.h`) | US | It writes `gFxSeq[2]` or `[3]`, and the array has 2 entries. The number goes into `gCamSwing.unk0`, an angle of the camera. | The macro writes the same half of `gCamSwing.unk0`. |
| Two VS functions and six step tables of SM (`PS1_INDEX`, `include/ps1_addr.h`) | US, JP | A number with a flag in bit 31 is an index. A PS1 address of 32 bits drops the flag. | The macro removes the flag. |
| Ten functions (`PS1_PARAM`, `PS1_ARG`, `include/ps1_addr.h`) | US, JP | A declaration is narrower than the function. | The host uses the type of the function, and cuts the value as the PS1 caller does. |

The evidence for the rows of `WDC_WEIGHT_SPREAD`, `WAGER_LOST_SPRITE` and `END_FX_SEQ` is
the C and the addresses of the objects on each disc (2026-12-24). No input file goes to
these three places, so no run was compared with the emulator there.

The evidence for the other rows is in `native-plan.md`, "The 3D functions, and the
battles". The runs there have the same GPU words as PCSX-Redux.

**An open point.** The first two rows, and `STAT_SLOTS` above, use
`#ifdef PSX` in game code. The seam rules in `PLAN.md` (section 4) permit only
`AVOID_UB` there. The owner permitted the three changes (2026-12-23), but
not the name of the conditional.

## 3. What is not in this ledger

- **A difference from the emulator only.** PCSX-Redux is not a PS1. The known
  differences in dither, reverb and the end of a CD sound are in
  `native-plan.md`. A measurement on a PS1 can move one of them here.
- **A stop.** A platform function that gets a case that it does not have stops
  the program with a message. That is not a silent difference.
