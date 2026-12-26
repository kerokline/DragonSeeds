# The wager battles: Wager_Run

Status: **measured** 2026-12-20 on the US disc, from the disassembly of
`Wager_Run` (`JOB/SM.X`, US `0x800AAFC0`-`0x800ADDCC`), read with splat
output in `asm/us/job/sm/sm_text_2928.s`, and from the matched C of
`Wager_PickOpponents` (`src/job/sm/800ADDCC.c`). Lines marked **inferred** or
**guess** are not measured. All addresses are US. An overlay address is
valid in `JOB/SM.X` only. The decoded dialogue was read to learn what a
step does ([`text.md`](text.md)). This doc does not quote it. The battle
block and the start of a battle are the same as for the tournament: see
[`tournament.md`](tournament.md).

## The scene

`Wager_Run` is scene 12 of `gSmSceneFuncs`. The map starts it from place
2. Before the map starts the scene, it clears save `+0x238` bit 0 and
calls `Wager_PickOpponents` (`TownMap_Enter`, near `0x800A1620`). So the three
opponents change on each visit.

| Word | US address | Use |
|---|---|---|
| Scene step | `D_8010D1FC` (`gSceneState[1]`) | The state of the `switch`, 28 cases |
| Sub-step | `D_8010D200` (`gSceneState[2]`) | Inner `switch` of step 3 (6 cases); the menu cursor of step 7 |
| Opponent cursor | `D_8010D204` (`gSceneState[3]`) | 0 to 2 |
| Work words | `D_8010D230[0..13]` | The setup clears words 0 to 14 |

When the scene starts, the function calls `Snd_LoadBgm(9)`, loads
`DT\S102.DAT` (string `0x8009DBEC`), and clears `D_8010D230[0..14]`. A
step value of 28 or more goes to the default case (`0x800ADD38`). It
writes 2 to the map cursor and `0x10001` to the scene word `0x8008A778`.

## The opponents (`Wager_PickOpponents`)

`Wager_PickOpponents` (matched) fills `gWagerOpponents`: three entries of 4 bytes.

| Byte | Meaning | How it is made |
|---|---|---|
| `b0` | The opponent: one of 10 | `Rng_Range(10)`. When the value is already in use, the next free value is used (wraps at 10). So the three are different |
| `b1` | A strength in percent | `q[0] + Rng_Range(q[1])`, from the pair of `0x800EA8EC` for the slot |
| `b2` | The type of the opponent dragon | `0x800EA8B4[b0]` is the species. Row `species` of `0x800E4A64` (4 bytes: a count `n`, then up to three types) gives the type at `1 + Rng_Range(n + 1)` |
| `b3` | Which of two taunt lines | `Rng_Range(2)` |

The strength pairs give 100 to 104 percent for slot 0, 104 to 108 for
slot 1, and 108 to 116 for slot 2. So slot 2 is the strongest.

The names of the 10 opponents are at `0x800E494C` (16 bytes each). The
names are text of the game. This doc does not give them.

## The state machine

The jump table is `0x8009DBF8` (28 words). "Next" is the value that the
step writes to the scene step.

| Step | Code | What it does | Next |
|---|---|---|---|
| 0 | `0x800AB30C` | Fade in. Sets `[6]` to `0xB0` | 1 |
| 1 | `0x800AB34C` | Slides the host in. Waits 30 frames | 2 |
| 2 | `0x800AB3D8` | Entry checks. Selects the line `[1]` and the refusal flag `[4]` (see "Entry checks"). Sets save `+0xC4C` bit 0 | 3 |
| 3 | `0x800AB5E8` | Shows the line. Inner table `0x8009DC68` (6). On the first visit it shows the welcome lines in a chain. With the refusal flag, it fades out, runs `Dragon_ApplyGrowth(0, 0, 0, 1)` (3 hours), and leaves | 4, or the map |
| 4 | `0x800AB97C` | Button setup | 5 |
| 5 | `0x800AB9B8` | Three buttons (labels `0x800EA890`) open in 10 frames | 6 |
| 6, 7 | `0x800ABA3C` | The menu, cursor `D_8010D200`. Button 0: step 12. Button 1 or cancel: 3 hours pass, step 8. Button 2: step 10 | 8, 10 or 12 |
| 8, 9 | `0x800ABC88` | Goodbye line, fade out, wait | 100 |
| 10, 11 | `0x800ABD70` | The rules | 4 |
| 12, 13 | `0x800ABE34` | "Select" line | 14 |
| 14 | `0x800ABEB4` | Sets the three wagers (see "The wagers") | 15 |
| 15 | `0x800ABF34` | Slides in three opponent panels. Waits 24 frames | 16 |
| 16, 17 | `0x800AC08C` | Opponent select, and the wager of slot 2 | 18 or 20 |
| 18, 19 | `0x800AC804` | Slides the panels out. Waits 30 frames | 4 |
| 20 | `0x800AC9BC` | Makes the opponent dragon (see "The opponent dragon") | 21 |
| 21 | `0x800ACF3C` | A taunt line and a yes/no question. Yes starts the battle | 22 (through the battle), or the map |
| 22 | `0x800AD6C0` | After the battle: the gains, and the comment line | 23 |
| 23 | `0x800AD750` | The comment of the opponent | 24 |
| 24, 25 | `0x800AD904` | Slides a panel. Waits 30 frames | 26 |
| 26 | `0x800ADAA0` | The record counters and the money | 27 |
| 27 | `0x800ADC0C` | The comment of the host | 8 |

### Entry checks (step 2)

The record is slot 0 (`0x80084670`). The checks run in this order.

| Test | Line | Refused |
|---|---|---|
| Record `0x2A` is 0, `0x2B` is 1, save `+0xC4C` bit 1 is clear, and save `+0xC4E` bit 2 is clear | 13. Sets `+0xC4C` bit 1 | Yes |
| `0x800E46DC[(path % 3) * 6 + stage]` is 6 | 14 | Yes |
| First visit (`+0xC4C` bit 0 clear): no dragon / cocoon / no weapon or reflector / ready | 2 / 3 / 1 / 0 | Yes / yes / yes / no |
| Later visits: no dragon / cocoon / no weapon or reflector / ready | 6 / 7 / 5 / `8 + Rng_Range(5)` | Yes / yes / yes / no |

"No dragon" is record `0x00` = 0. "Cocoon" is record `0x03` = 0. "No
weapon or reflector" is `0x6F` of 100 or more, or `0x75` of 78 or more.
These are the same tests as the tournament. The wager place does not
refuse a wild dragon (`0x00` = 2), and it has no closing hour.

**inferred** from the dialogue: line 13 is a warning about the WDC
champion. It comes once, when the dragon won WDC rank B and has not seen
the second WDC event ([`tournament.md`](tournament.md)). Line 14 tells the
player that the dragon is too strong for this place. Table `0x800E46DC`
(3 rows of 6) has the value 6 only for path group 2 at stage 4 and 5.

### The wagers (steps 14 to 17)

Step 14 sets the wager of each slot in `D_8010D25C`-`D_8010D264`
(`D_8010D230[11..13]`) from `0x800EA89C` (three pairs of words). The
second word of a pair is used when the money (save `+0x224`) is more
than 1000. The rule that results is in "What this means for a player".

In step 17, pad masks `0x8000` and `0x2000` move the opponent cursor
(0 to 2, no wrap). On slot 2 only, masks `0x4000` and `0x1000` change the
wager by 1000, from 1000 to 9000. The wagers of slots 0 and 1 are fixed.

Mask `0x40` confirms. When the money is less than the wager, the step plays
sound 4 and stays. When not, it goes to step 20. Mask `0x10` goes to step 18
and back to the menu. The panel shows the wager (`Text_DrawNumber`
(`0x800BF5CC`)), the money, the names, and a taunt from `0x800E7844` (index
`b0 * 2 + b3`).

### The opponent dragon (step 20)

The opponent is slot 0 of the second save block, as in the tournament.
Step 20 writes only these fields:

| Field | Value |
|---|---|
| `0x7C` (species of the battle) | `0x800EA8B4[b0]` |
| `0x7E` (form) | From the form table `0x800E4694`, with the player's stage and the opponent path below |
| `0x02` (type) | `b2` |
| `0x6F`, `0x75` (weapon, reflector) | `Wager_PickGear(0, stage)` and `Wager_PickGear(1, stage)`, with the player's stage |
| `0x70`-`0x7A` | The four bytes of each gear row, as in the tournament |
| `0x3A`, `0x3C` (HP) | Player's HP times `b1` / 100. It stops at 999.90 |
| `0x46`, `0x48` (SPECIAL) | Player's SPECIAL times `b1` / 100. It stops at 999.90 |
| `0x60` (ATTACKS) | Player's ATTACKS times `b1` / 100. It stops at 99 |
| `0x64` | Player's `0x64` times `b1` / 100. It stops at 999 |
| `0x62` | 40, fixed (store to `0x800856D2`, `0x800ACF08`) |

The opponent path is the player's path plus 6 when it is less than 6,
and minus 6 when not. When the player's stage is 4 or more, the path
becomes the first of its group of three (0, 3, 6 or 9, inner table
`0x8009DC80`). So the opponent has the "other" branch of the player's
form tree. **inferred** from the form table: the paths 0 to 5 and 6 to 11
are the two halves of the tree.

The step writes no species byte (`0x01`), no weight, no SPEED and no
MUSCLE. The values left in the slot from the last battle stay.
**inferred**: the battle uses the derived values `0x62` and `0x64`, not
SPEED and MUSCLE, so the scaled values are the ones that count.

The player's own gear bytes `0x70`-`0x7A` and `0x7C`/`0x7E` are also
filled, as in the tournament.

### The battle (step 21)

On yes, the step fills the battle block `gBattleCtx` at `0x800AD138`:

| Word | Value |
|---|---|
| `[0]` | `0x1000C`: scene 12 with the start flag. This is the store at `0x800AD164` |
| `[1]` | 22 (step 22) |
| `[2]` | 4 (no division) |
| `[3]` | The opponent cursor |
| `[4]` | The wager |
| `[5]`-`[12]` | 0 |

The battle parameters at `0x80084340` are halfwords 1, 1, 0, and byte
`+6` is 1. Then it writes `0x10009` to `gStoryState`, and `VS.X` runs.

### After the battle (steps 22 to 27)

1. Step 22 runs `Dragon_ApplyGrowth(1, 0, 0, 1, g1, g2, g3)` with the
   three gains of the battle block. So a wager battle trains and takes 3
   hours.
2. Step 23 shows the comment of the opponent: `0x800E918C` after a win,
   `0x800E9DE4` after no win. The index is `b0 * 2 + Rng_Range(2)`.
3. Step 26 changes the record and the money:
   - Record `0x2C` (fights) gets 1.
   - On a win (`[6]` is 0): `0x2E` (wins) gets 1, and `0x32` (kills) gets
     1 when `[9]` is 1. The money gets the wager. It stops at 99,999,999.
     The host line is `Rng_Range(5)`.
   - On no win: `0x30` gets 1, and the money loses the wager. The host
     line is 5. When `[8]` is 1, record `0x00` becomes 0 (the dragon is
     dead), and the host line is 6.
   - The counters stop at 9999.
4. Step 27 shows the host line (`0x800EA2D0`) and goes to the goodbye
   step 8.

## What this means for a player

- Three opponents wait on each visit. They are different, and they change
  each time the player comes in.
- An opponent is a copy of the player's dragon, made 0 to 16 percent
  stronger in HP, SPECIAL, ATTACKS and power. Its form is from the other
  branch of the form tree.
- A win pays the wager. A loss costs the wager. The player cannot wager
  more money than they have.
- With 1000 or less money, the wagers are 50, 100 and 1000. With more,
  they are 500, 1000 and 1000. Only the strongest opponent takes a wager
  from 1000 to 9000, in steps of 1000.
- A wager battle counts as a fight in the record, trains the dragon, and
  takes 3 hours. The dragon can die.
- The wager place has no closing hour, and it accepts a wild dragon.

## Compared with other docs

- [`names.md`](names.md), "Not done": the value that `Wager_Run` stores
  to `gBattleCtx` at `0x800AD164` is `0x1000C`: the scene to start after
  the battle (12) with bit 16 set.

## Not done

- Steps 4 to 13 are read for the next step only. The button and panel
  draw code is not traced.
- The inner steps of step 3 are read in outline.
- The "no" path of step 21 is read in outline: it fades out and leaves.
  Whether time passes on that path is not checked.
- What `VS.X` does with `[2]` = 4 and with byte `+6` = 1.
- Whether the values left in the opponent slot can come from the
  tournament (both use the same slot) is not tested in the game.
- JP (`0x800A945C`) is not compared.

## For a matching try

| Item | Value |
|---|---|
| Size | `0x2E0C` bytes, 2947 instructions |
| Frame | `0x68`. Saves `$ra` (`0x64`), `$fp`, `$s7`-`$s0` (`0x60`-`0x40`) |
| Calls | 164 `jal` |
| Jump tables | `0x8009DBF8` (28), `0x8009DC68` (6, step 3), `0x8009DC80` (12, the path groups of step 20) |
| Strings | `0x8009DBEC` (`DT\S102.DAT`) |

Callees, by count: `Sprite_Set` (`0x8001AE4C`) 26, `Snd_PlaySe` 17,
`GsSortSprite` (`0x80035610`) 14, `Text_DrawGlyph` 13, `Dlg_ResetText`
(`0x800BF980`) 11, `Dlg_DrawText` 11, `Dlg_AnimateFace` (`0x800BFC08`) 7,
`Text_DrawNumber` 7, `Dlg_DrawPageIconIfMore` (`0x800BFAE4`) 6,
`Portrait_Draw` (`0x800193DC`) 6, `Fade_Start` 5, `Text_SetGlyphStyle` 5,
`Gear_Level` 4, `Dragon_ApplyGrowth` 4, `Menu_OpenScale` (`0x800BFCCC`) 3,
`GsSortPoly` (`0x80035440`) 3, `Snd_FadeBgm` (`0x8001A840`) 3, `Rng_Range`
3, `Wager_PickGear` 2, `Dlg_DrawPageIcon` (`0x800BFB7C`) 2, `Menu_DrawList`
(`0x800BCA04`) 2, and one call each of `Box_Set` (`0x8001AF50`),
`Tim_LoadEntryAt` (`0x8001AD7C`), `Tim_LoadBackground` (`0x8001ACC4`),
`Menu_ResetChoiceBox`, `Snd_PlayBgm` (`0x8001A7B8`), `Menu_DrawChoiceBox`,
`Dlg_InitWindow` (`0x800197AC`), `Portrait_Load` (`0x80019130`),
`Snd_LoadBgm` (`0x800187F4`), `File_Load` (`0x800168F4`).

Globals and proposed C types:

| Global | Type |
|---|---|
| `gWagerOpponents` | `struct { u8 who, pct, type, taunt; }[3]` (the matched C calls it `S4`) |
| `gSceneState` (`0x8010D1F8`) | `s32[]`: `[1]` step, `[2]` sub-step, `[3]` opponent cursor |
| `D_8010D230` | `s32[14]`; `[11..13]` are the wagers |
| `gWagerStakes` | `s32[3][2]` |
| `gWagerSpecies` | `u8[10]` |
| `gDragonClassTable` | `u8[3][6]` |
| `gModelForms` | `u8[12][6]` |
| `gBattleCtx` | `s32[13]` (the battle block) |
| `gSave` | the save blocks. Money at `+0x224` (`D_80084574`) is read as its own symbol in step 17 |
| `D_800856D2` | the `0x62` field of the opponent, used as its own symbol |
| `gWagerGreetTexts`, `gWagerTauntTexts`, `gWagerWinTexts`, `gWagerLossTexts`, `gWagerAfterTexts` | `u16 *[]` (pointer tables of lines) |

Look-alike matched code to start from:

- `ForestFarewell_Run` (`src/job/sm/800B88F8.c`): the same scene setup,
  the `D_8010D230` clear loop, and the `switch (gSceneState[1])`.
- `Dragon_CalcDamageEvasion` (`0x800BF310`, `src/job/sm/800BF310.c`) for the
  record layout of `gSave[1].unk320[0]` and for the gear table rows.

Odd things:

- Step 20 reads the player's fields with `gSave + 0x3xx` and writes
  the opponent's with `+ 0x13xx` from the same base register. So the C
  indexes one array of two save blocks, as `Dragon_CalcDamageEvasion` does.
- Each percent scaling uses a division by 100 (`0x51EB851F` multiply),
  then a cap test, then a second division to split the whole part from the
  fraction.
- Step 2 tests the record bytes `0x2A` and `0x2B` with one word load at
  `+0x348` and the mask `0xFFFF0000`, against `0x01000000`. The C probably
  reads a `u32` or compares a halfword at `0x2A`.
- Steps 8 and 27 both use the goodbye path. Step 8 keeps a second
  sub-step in `D_8010D230[0]`.
