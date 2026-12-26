# The battle: JOB/VS.X, first half

Status: **measured** 2026-12-20 on the US disc, from the matched C of
`JOB/VS.X` (`src/job/vs/`) and the splat disassembly of the functions
that were not matched then. Since round 14 (2026-12-21), each function
of `JOB/VS.X` is matched, `0x8009FCE0` too. Lines marked **inferred**
or **guess** are not measured. All addresses are US. A VS address is valid in `JOB/VS.X`
only, because all overlays load at `0x8009D718`.

VS has no text, so the evidence is the code, the SDK calls and the
dragon record fields of [`breeding.md`](breeding.md). The rendering and
the later phases are in `battle-systems.md` (another pass). The split
question for `0x8009FCE0` is in [`vs-split.md`](vs-split.md).

## Summary

- VS runs one phase function each frame from a table of 9. The state
  word has the same form as the SM scene words: the index, and bit 31
  when a phase starts.
- Each fighter gets its values from a dragon record of the save block.
  Fighter `i` reads save block `i`.
- A turn has one command for each fighter. The command with the lower
  number acts first. There are 7 command numbers and 6 handlers.
- Damage is `base * (100 + v) / 100`. `v` is a random spread, plus a
  bonus that changes during the battle, plus 50 on a critical hit, plus
  or minus 10 from the type.
- The type rule is a cycle of three: Fire beats Storm, Storm beats Aqua,
  and Aqua beats Fire. It changes the damage of a special attack only.
- The distance between the fighters has three steps. A physical attack
  hits only at the near step.

## The frame

`Battle_RunFrame` (`0x800B9644`, matched) is the VS frame function. No VS
code calls it. The five exe battle states call it once each frame:
`0x8001B9A0`, `0x8001BA70`, `0x8001BB54`, `0x8001BC48` and `0x8001BD38`
([`modes.md`](modes.md), read 2026-12-21).

1. It stores `gPadPressed` in `gBattlePadPressed` (`0x800F0570`, US only),
   masked by the battle mode `0x80084342`. Modes 0 and 1 keep player 1 only
   (the low 16 bits), mode 2 keeps both players, and mode 3 gives 0.
2. When `gPadPaused` is not 0, it saves the phase and sets phase 8. It sets
   bit 20 (`0x100000`) of `gBattleFlags` (`0x800EDC00`). When `gPadPaused`
   is 0 again, it puts the phase back. `gPadPaused` (`0x8005ACA8`) is the
   return value of `Pad_DisconnectPause` ([`modes.md`](modes.md)). So phase
   8 is the hold while a controller is disconnected. Phase 7 is the menu
   that START opens (read 2026-12-21).
3. It calls the phase function `gBattlePhaseFuncs[gBattlePhase]`.
4. When bit 16 (`0x10000`) of `gBattleFlags` is set, it calls the draw
   functions. `Fighter_DrawBoth` (`0x800BFFF4`) draws the two fighters (see
   "The draw of a fighter").

### The state words

| Address | Type | Meaning | Evidence |
|---|---|---|---|
| `gBattlePhase` (`0x800F0518`) | `s32` | The phase: an index into `gBattlePhaseFuncs` (`0x800C793C`). Bit 31 is set when a phase starts, and the phase clears it after its setup | `Battle_RunFrame`, `Battle_ResolveRound` (`0x800BB5A0`), `Battle_End` (`0x800BD118`), `Battle_PauseMenu` (`0x800BE954`) |
| `gBattlePhaseFuncs` | `void (*[9])(void)` | The phase table | `.data`, 9 function addresses |
| `gCurPhaseFunc` | `void (*)(void)` | The phase function of this frame | `Battle_RunFrame` |
| `gBattleFlags` | `s32` | Flags. See the next table | |
| `gBattleState` (`0x8008D610`) | `s32 [22]` (exe BSS) | Battle words. Index 2 is the distance. Index 21 (`D_8008D664`) is the step of phase 6 | `Battle_Init` (`0x800BEA9C`), `Battle_CmdAdvance` (`0x800BB788`), `Battle_End` |

Bits of `gBattleFlags` that this pass read:

| Bit | Set by | Used by |
|---|---|---|
| `0x1`, `0x2` | `Battle_Init` (start value `0x02000003`) | Cleared at the start of each turn (`Battle_ResolveRound`) |
| `0x600` (bits 9, 10) | The evade bits of fighter 0 and 1: `gEvadeBits[i]` (below) | Cleared by `Battle_ResolveRound`, `Battle_EvadeRealign` (`0x800BCB40`), `Battle_EvadeBoth` (`0x800C4478`) and `Battle_End`. `Fighter_DrawBoth` gives `(gBattleFlags >> 9) & 3` to `Fx_StartEffects` (`0x8009E698`) |
| `0x10000` | `Battle_Intro` (`0x800B9F70`, phase 2) | `Battle_RunFrame` draws the battle only when it is set |
| `0x100000` | `Battle_RunFrame`, while `gPadPaused` is not 0 | Effect timers stop (`gFxPaused` (`0x800EDAD0`)) |
| `0x1000000`, `0x2000000` | `Battle_Init`, `Battle_End` | Extra draw calls in `Battle_RunFrame` |
| `gEvadeBits[i]` | A command handler, when fighter `i` evades | `Battle_PlayRound` (`0x800BC248`) does not apply damage to `i` (read) |
| `gCriticalBits[i]` (`0x200000`, `0x400000`) | `Battle_CmdAttack` (`0x800BB920`), on a critical hit by fighter `i` | `Fx_SeqAttack` (`0x800C32E8`) |

### The phases

| Index | Function | Matched | What it does |
|---|---|---|---|
| 0 | `Battle_Load` (`0x800B98B4`) | yes | Not traced here. See `battle-systems.md` |
| 1 | `Battle_Init` | yes | Sets up the battle: the fighter values (next section), the distance 1, the flags, and calls to exe set-up functions that are not read. Then phase 2 |
| 2 | `Battle_Intro` | yes | Not traced here. See `battle-systems.md` (the intro) |
| 3 | `Battle_EnterCommands` (`0x800BA3B4`) | yes | Not traced here. It has the jump table `0x8009E310` (5 cases). See `battle-systems.md` (command entry and the CPU) |
| 4 | `Battle_ResolveRound` | yes | Resolves the turn (see "The turn"). Then phase 5 |
| 5 | `Battle_PlayRound` | yes | Reads `gPendingDamage` (`0x800EDB38`) at `0x800BC4E4` and `0x800BC984`. See `battle-systems.md` (the round, where the damage is subtracted from the HP) |
| 6 | `Battle_End` | yes | Runs one of 4 steps from `gBattleEndFuncs[D_8008D664]` (`gBattleEndFuncs` is `0x800C8E4C`) |
| 7 | `Battle_PauseMenu` | yes | The START menu. Opens the exe menu `OptMenu_Run` (`0x8001BF7C`), the menu that SM scene 7 opens. In battle mode 0 it opens the menu of the disconnect pause (`0x80014E48(0)`) and starts phase 8, with phase 3 as the phase to go back to |
| 8 | `Battle_PadPause` (`0x800C46F4`) | yes | The disconnect pause. Calls `Pad_SetVibration` (`0x80015810`) four times, to stop both motors of both pads. `Battle_RunFrame` sets this phase while `gPadPaused` is not 0 |

The step `Battle_EndTwoPlayerDraw` (`0x800BDCD0`) of phase 6 copies the HP
of the two fighters (`gFighterStatus[0].unk0`, `[1].unk0`) to `gBattleCtx +
0x34` and `+ 0x38`. `gBattleCtx` is the exe block that SM uses to start a
scene ([`names.md`](names.md)). **inferred**: this is how the result goes
back to the town.

## The fighters

VS keeps the fighters in parallel arrays, not in one struct. The index
is the fighter, 0 or 1.

### From the dragon record to the fighter

`Battle_Init` reads the record of fighter `i` from save block `i`:
`0x80084350 + i * 0x1000 + 0x320 + slot * 0x82`. The slot is the `s16`
at `0x80084348 + i * 2`. Record offsets are from
[`breeding.md`](breeding.md).

`gFighterStats` (`0x800EE5B8`): the fixed values of a fighter, `0x40` bytes each. The C
type is in `src/job/vs/800BEA9C.c`.

| Offset | Value | From the record | Used by |
|---|---|---|---|
| `0x00` | type, 0 to 2 | `0x02` (TYPE: 0 Fire, 1 Aqua, 2 Storm) | The type rule (`Battle_CmdSpecial`) |
| `0x04` | specials left | `0x60` (ATTACKS) | A special attack needs it above 0 |
| `0x08` | special power | `0x46` (SPECIAL, whole part) / 7 | Special damage |
| `0x0C` | HP | `0x3A` (HP, whole part) | Copied to the HP of the battle |
| `0x1C` | evasion, percent | `0x62` / 5 | The evasion test |
| `0x24` | attack power | `0x64` | Physical damage |
| `0x28` | critical chance, percent | `0x72` | The critical test |
| `0x2C` | reflect value | `0x78` | A reflect returns damage only when it is above 0 |
| `0x30` | `100 - x` | `0x76` | The reflect percentage |
| `0x34` | -1 | | Cleared each turn |
| `0x38` | species | `0x7C`, less 10 when 10 or more | The row of the table `0x800C8E74` |
| `0x3C` | form, 0 to 10 | `0x7E` | The size class and the model |

So two values that [`breeding.md`](breeding.md) calls derived are the
battle values: `0x64` is the attack power, and `0x62` gives the evasion.
This agrees with the guess there that `0x64` is a power from MUSCLE and
that `0x62` is a speed rating.

`0x72`, `0x76` and `0x78` come from the gear of the dragon. `0x72` is word 4
of the weapon row (`gWeaponStats`, by record `0x6F`). `0x76` and `0x78` are
words 2 and 4 of the reflector row (`gReflectorStats`, by record `0x75`).
Read in CM `0x8009F830` (2026-12-21), which also writes `0x7C` (the species)
and `0x7E` (the form).

`gFighterStatus` (`0x800EEDF8`): the values that change in the battle,
`0x24` bytes each.

| Offset | Start value | Meaning |
|---|---|---|
| `0x00` | HP (`gFighterStats.0x0C`) | HP. Written back to `gBattleCtx` (above) |
| `0x04` | special power | A copy |
| `0x08` | reflect value | A copy |
| `0x0C` | 0 | Count of physical attacks made |
| `0x10` | 0 | Count of special attacks made |
| `0x14` | 0 | The bonus, from -50 to 50 (see "Damage") |
| `0x18` | 0 | Count of attacks that the fighter avoided: physical attacks of the other fighter out of range, and attacks that it evaded. `Battle_EvadeCircle` (`0x800BCDE0`) adds 1 for the evade, and takes 1 from `0x0C` or `0x10` of the attacker |
| `0x1C` | 0 | not known |
| `0x20` | 0 | HP at the start of the round (`Battle_PlayRound`) |

Other per-fighter values:

| Address | Type | Meaning | Evidence |
|---|---|---|---|
| `gCommands` (`0x800EDB68`) | `s32 [2][2]` | The command of each fighter, in two slots. `gBattleRound` (`0x800EDB78`) selects the slot: 1 when slot 0 of fighter 0 is -1. `battle-systems.md` reads a turn as two rounds, one for each slot | `Battle_ResolveRound` |
| `gPendingDamage` | `s32 [2]` | The damage to fighter `i` this turn, -1 for none | The command handlers |
| `gCommandUser` (`0x800EE5B0`), `gCommandTarget` (`0x800EF888`) | `s32` | The fighter that acts now, and the other fighter | `Battle_ResolveRound` |
| `gAiMood` (`0x800EEE48`) | `s16 [2]` | The mood of a CPU fighter (`battle-systems.md`, "The CPU"). Values 1 and 2 change the evasion test. Set to -1 at the start | `Battle_CmdAttack`, `Battle_Init` |
| `gFighterModels` (`0x800EEE50`) | `0x140` bytes each | The model of the fighter. **inferred**: 20 `GsDOBJ2` of 16 bytes, because `+0x04` is a `GsCOORDINATE2 *` and the effects use `+0x20`, `+0x30` and `+0x50` as more objects | `Fx_DrawAuraMotes` (`0x800B6B44`), `Fx_DrawFighterEffects` |
| `gFxSizeClass` (`0x800ECF30`) | `s16 [2]` | Size class from the form: 0 for forms 0-2, 1 for 3-4, 2 for 5-8, 4 for 9, 3 for 10 | `Fx_BuildPrims` (`0x800B82C0`), `0x800B8310` |
| `gFxType` (`0x800EC0F8`) | `s16 [2]` | A copy of the type | `Fx_BuildPrims` |
| `gFighterAnim` (`0x800EDBB8`) | `0x14` bytes each | `+0x00` animation number, `+0x04` frame. **inferred** from `Model_PoseAndDraw(anim, frame, ...)` in `Fighter_DrawBoth` | |

## The distance

`gBattleState[2]` (`0x8008D618`) is 0, 1 or 2. Phase 1 sets it to 1.
**inferred**: it is the distance, because the move commands change it
by 1 within 0 to 2, a physical attack hits only at 0, and
`Fx_DrawFighterEffects` sets a depth of `0x8FC`, `0xAF0` or `0xCE4` from it.

## The turn

`Battle_ResolveRound` (phase 4) runs the command handlers of both fighters:

1. The fighter with the lower command number acts first. With the same
   number, fighter 0 acts first.
2. It calls `gCommandFuncs[command]` (`gCommandFuncs` is `0x800C8D28`) for
   the first fighter, then swaps the two fighters and calls the handler of
   the second.
3. It limits each bonus (`gFighterStatus.0x14`) to -50 to 50.
4. It sets phase 5.

So the order in a turn is: moves, then physical attacks, then special
attacks, then reflects, then waits.

| Command | Handler | Matched | What it does |
|---|---|---|---|
| 0, 1 | `Battle_CmdAdvance` | yes | Move nearer. When the other fighter moves away (2), only the positions change. If not, at distance 0 the command becomes 6. Otherwise the distance goes down by 1 |
| 2 | `Battle_CmdRetreat` (`0x800BB850`) | yes | Move away. When the other fighter's command is 1, only the positions change. If not, at distance 2 the command becomes 6. Otherwise the distance goes up by 1 |
| 3 | `Battle_CmdAttack` | yes | Physical attack |
| 4 | `Battle_CmdSpecial` | yes | Special attack |
| 5 | `Battle_CmdReflect` (`0x800BC098`) | yes | Reflect |
| 6 | `Battle_CmdWait` (`0x800BC1CC`) | yes | Wait |

The names of the commands are **inferred** from what each handler does.
Commands 0 and 1 have the same handler. The difference between them is
not found. The move-away handler tests for 1 only, not 0.

## Damage

`r(n)` below is a random number from the library function `rand`
(`0x80049D70`), `(rand & 0xFF) * n >> 8`, so from 0 to `n - 1`.

### Physical attack (command 3)

At a distance above 0 the attack does nothing. The other fighter's
`0x18` count goes up by 1, and the bonus of the attacker goes down by 5.

At distance 0:

1. **Evasion.** The test is skipped when the attacker's state
   (`gAiMood`) is 1 or the target's state is 2. If not, `t` is
   `r(100)`, or half of it when the attacker's state is 2 or the
   target's state is 1. When the target's evasion is `t` or more, and the
   target's command is not also 3, the target evades. The game sets the
   evade bit of the target, and the attacker's bonus goes down by 5.
2. **Spread.** `v = r(21) - 10 + bonus`.
3. **Critical.** When `(rand & 0xFF) * 25 >> 6` (0 to 99) is less than
   the critical chance, and the target did not evade, `v` goes up by 50
   and the game sets the critical bit of the attacker.
4. **Damage.** `attack power * (v + 100) / 100`, to `gPendingDamage` of the
   target. The attack count goes up by 1.

So two attacks at the same time cannot be evaded.

When both evade bits are set, `Battle_EvadeBoth` (`0x800C4478`) adds 5 to
the bonus of each fighter whose command is not 4. But both tests read the
command of fighter 0. **guess**: this is an error in the original code, and
the second test was for fighter 1.

### Special attack (command 4)

1. The attacker needs a special left (`gFighterStats.0x04` above 0). If not,
   nothing happens. The handler does not subtract 1. `battle-systems.md`
   finds the subtraction in phase 3 and in `Fx_SeqSpecial` (`0x800C3608`).
2. When the target's command is 3, the distance is 0, and the attacker
   did not evade, the special is lost. So a physical attack at close
   range stops a special.
3. `v = r(11) - 5 + bonus`, then the type rule changes `v` by 10.
4. Damage: `special power * (v + 100) / 100`, to the target.
5. When the target's command is 5 (reflect), the handler stops here.
6. If not, the special count goes up by 1, and the evasion test of the
   physical attack runs (without the test of command 3).

### The type rule

`Battle_CmdSpecial`, `0x800BBC78`, a `switch` on the attacker's type:

| Attacker | Target Fire | Target Aqua | Target Storm |
|---|---|---|---|
| Fire (0) | 0 | -10 | +10 |
| Aqua (1) | +10 | 0 | -10 |
| Storm (2) | -10 | +10 | 0 |

The value is added to `v`, so the damage changes by about 10 percent.
Fire beats Storm, Storm beats Aqua, and Aqua beats Fire. The physical
attack has no type rule.

This is the only three-way rule in the turn code. The owner's account of
rock-paper-scissors rules (not measured) agrees with it.

### Reflect (command 5)

When the other fighter makes a special attack and has a special left:

1. The damage of that special to the reflecting fighter is cancelled
   (-1).
2. When the reflect value (`0x2C`) is above 0, the attacker takes
   `damage * (r(11) + x - 5) / 100`, with `x` the record byte `0x76`. So
   the reflected part is from `x - 5` to `x + 5` percent.

A reflect has no effect on a physical attack.

### Wait (command 6)

When the fighter takes no damage this turn, or evades, its bonus goes up
by 10.

### What the bonus does

The bonus (`gFighterStatus.0x14`) is added to `v` of each attack, so each
point is 1 percent of damage. A miss out of range, or an evaded attack,
costs 5. A wait with no damage gives 10. The limit is 50 either way.

## The draw of a fighter

`Fighter_DrawBoth` (matched) draws both fighters each frame:

1. For each fighter it animates the model (`Model_PoseAndDraw` with the
   animation and frame of `gFighterAnim`).
2. When the fighter's form is 10 and the animation is 0, 1, 2 or 6, it sets
   `gFxAuraType[i]` (`gFxAuraType` is `0x800C474C`) to the type + 1. Then
   `Fx_DrawFighterEffects` calls `Fx_DrawAuraMotes`, which draws 16 small
   moving sprites near the fighter, with a texture from the type.
   **inferred**: a form 10 dragon has a glow in the colour of its type.
3. It calls `Fx_StartEffects` one time.
4. It calls `Fx_DrawFighterEffects(i)` for each fighter, unless
   `gBattleState[18]` hides it.

### The effect flags

`gFxOn` (`0x800ED6A0`) and `gFxDone` (`0x800EB878`) are `s16 [30][2]`, by
effect and fighter. `Fx_Init` (`0x800B9308`, matched) clears all of `gFxOn`
and sets all of `gFxDone` to 1. It also clears rows 0 to 4 of the action
rows `gFxAction` (`0x800EC0C8`), but not row 5. An effect is drawn while its
flag in `gFxOn` is not 0. At its end it sets the flag to 0 and `gFxDone` to
1. Details are in [`vs-split.md`](vs-split.md).

### Fx_StartEffects: starts the effects

Matched in round 11: `src/job/vs/8009E698.c`.

Status: **measured** for the code shape, **inferred** for the meaning.

- `void Fx_StartEffects(s32 bits)`, 1,290 instructions, frame `0x18`,
  saves `$s0`-`$s3`. A leaf: it calls nothing. No jump table.
- One caller: `Fighter_DrawBoth`, with `(gBattleFlags >> 9) & 3`. Bit 0 and
  bit 1 are kept in a local `s16 [2]`, indexed by `i == 0`. So fighter 0
  tests bit 1 and fighter 1 tests bit 0.
- First it sets `gFxHitScale[i]` from the size class: 0 for class 0,
  `0x200` for class 3, `0x100` for the others.
- Then, for each fighter, it reads the state `gFxAction[i]` and the
  value `gFxFrame[i]`. At the values 37, 47, 50 and 74 it sets one or
  more flags of `gFxOn` to 1 or 2, and clears others with
  `gFxDone`, `gShotFrame` (`0x800ED67C`), `gHitBurstFrame` and `gFxActionDone`.

**inferred**: this is the place where an action starts its effects at a
fixed point of the action. `gFxFrame` (`0x800EC0FC`) is the frame of the
running sequence: `Fx_RunSequences` (`0x800C3218`) adds 1 each frame, and
the start of a sequence sets it to 0 (read 2026-12-21).

A special that a reflect sends back is action value 2. At its end, the code
stores 0 to the action of Fire and Storm, but 1 to the action of Aqua.
**guess**: this is an error in the original code. By reading, the Aqua
action then ends one frame later.

### Fx_DrawFighterEffects: draws the effects of one fighter

`void Fx_DrawFighterEffects(s16 i)`. One function of 12,386 instructions with
27 effect blocks. See [`vs-split.md`](vs-split.md).

### Fx_DrawChargeFire10, Fx_DrawChargeAqua10, Fx_DrawChargeStorm10: effects 11, 12, 13

Each takes the fighter `i`. `Fx_DrawFighterEffects` calls each one when its
flag (`gFxOn` offset `0x2C`, `0x30`, `0x34`) is not 0. The three
share the timer `gFxChargeTimer[i]` and stop after 37 frames.

| Function | Instr. | Frame | Draws (**inferred** from the helpers) |
|---|---|---|---|
| `Fx_DrawChargeFire10` (`0x800B1B58`) | 781 | `0xD8` | Up to 5 parts in the slots `gChargeFireRingAges[i][5]` (-1 is a free slot). Three `rtps` each. Uses the object `gFighterModels[i]` |
| `Fx_DrawChargeAqua10` (`0x800B278C`) | 645 | `0xB0` | A ring of 8 quads (`Fx_DrawRing8` (`0x800B06F4`)) and a ring of 16 quads (`Fx_DrawRing16` (`0x800B0918`)), with a scale (`ScaleMatrix`) |
| `Fx_DrawChargeStorm10` (`0x800B31A0`) | 1,137 | `0xC0` | A ring of 8 quads, with `rsin` and `rcos` (`Fx_DrawAuraMotes` uses the same pair) |

### Fx_DrawShotLarge: effects 18 to 26

`void Fx_DrawShotLarge(s32 i, s32 k, s32 n)`. `Fx_DrawFighterEffects` calls
it with `k` from 18 to 26 and `n = k - 18`. 2,552 instructions, frame
`0x1B8`.

- It reads a value from `gShotLargeReach[n]`.
- It keeps its state in `gShotFrame[i]`. When the state is 0 it sets up
  the effect: clears `gShotReturnHitFrame`, `gShotHitFrame`, `gShotReturning`,
  `gShotReturnFrame` for the fighter, and sets `gShotLength[i]` to 13 when the
  flag of `k` is 1, or to 10. The state 26 (`0x1A`) has its own branch.
- It draws with the mesh helpers: `Fx_DrawMeshFlat` (`0x800B1114`) (flat
  triangles and quads), `Fx_DrawBeamMesh` (`0x800B15B4`, shaded triangles
  and quads), `Fx_DrawRing8` and `Fx_DrawRing16` (rings).
- It uses many tables in `.data` (`0x800C9800`-`0x800CB810`).

Effects 1, 4 and 5 (the special of Fire, Aqua and Storm) hand their work
to this function for the size classes 2, 3 and 4. So effects 18 to 26 are
the special of three types in three size classes
([`vs-split.md`](vs-split.md), read 2026-12-21):

| Size class | Forms | Fire | Aqua | Storm |
|---|---|---|---|---|
| 3 | 10 | 18 | 19 | 20 |
| 2 | 5 to 8 | 21 | 22 | 23 |
| 4 | 9 | 24 | 25 | 26 |

## For a matching try

| Function | Instr. | Frame | Saved | Jump tables | Callees |
|---|---|---|---|---|---|
| `Fx_StartEffects` | 1,290 | `0x18` | `$s0`-`$s3` | none | none |
| `Fx_DrawFighterEffects` | 12,386 | `0x310` | `$s0`-`$s7`, `$fp`, `$ra` | none | see [`vs-split.md`](vs-split.md) |
| `Fx_DrawChargeFire10` | 781 | `0xD8` | `$s0`-`$s7`, `$fp`, `$ra` | none | `RotMatrixZYX` (`0x80034DD0`), `GsGetLw` (`0x800385E0`, 2), `GsGetLs` (`0x800388A0`, 2), `GsSetLsMatrix` (`0x8003682C`, 2) |
| `Fx_DrawChargeAqua10` | 645 | `0xB0` | `$s0`-`$s7`, `$fp`, `$ra` | none | `RotMatrixZYX` (3), `ScaleMatrix` (`0x80034460`, 2), matrix calls (3 each), `Fx_DrawRing8`, `Fx_DrawRing16` |
| `Fx_DrawChargeStorm10` | 1,137 | `0xC0` | `$s0`-`$s7`, `$fp`, `$ra` | none | `RotMatrixZYX` (3), `ScaleMatrix` (2), matrix calls (3 each), `rsin` (`0x800340D0`), `rcos` (`0x800341A0`), `TransMatrix` (`0x80034430`), `Fx_DrawRing8` |
| `Fx_DrawShotLarge` (`0x800B4364`) | 2,552 | `0x1B8` | `$s0`-`$s7`, `$fp`, `$ra` | none | matrix calls (10 each), `RotTrans` (`0x80034B10`, 6), `RotMatrixYXZ` (`0x80034B40`, 4), `SetRotMatrix` (`0x800345A0`, 4), `SetTransMatrix` (`0x800345D0`, 4), `ScaleMatrix` (4), `Fx_DrawRing8` (4), `ratan2` (`0x80035060`, 2), `Fx_DrawMeshFlat` (2), `Fx_DrawRing16` (2), `rsin` (2), `rcos` (2), `Square0` (`0x800349D8`), `SquareRoot0` (`0x80034350`), `Fx_DrawBeamMesh` |

"Matrix calls" is the sequence `GsGetLw`, `GsGetLs`, `GsSetLsMatrix` with
`(GsCOORDINATE2 *, MATRIX *)`, as in the matched `Fx_DrawAuraMotes`.

Notes for each:

- `Fx_StartEffects`: all globals are `s16 [2]` arrays read as `base + i * 2`
  (`gFxSizeClass`, `gFxHitScale` (`0x800EC888`), `gFxAction`,
  `gFxActionPrev` (`0x800EC100`), `gFxOn`, `gFxChargeTimer` (`0x800ECF78`),
  `gHitBurstFrame`, `gFxActionDone`, `D_800EB870`, `gFxFrame`, `gFxDone`,
  `gShotFrame`). The loop counter is an `s16` (`sll 16`/`sra 16` pairs). It
  keeps many base addresses in registers, so the C probably has local
  pointers or GCC hoisted them. Start from `Fx_Init` (the same arrays as
  `s16 [][2]`).
- `Fx_DrawChargeFire10`, `Fx_DrawChargeAqua10`, `Fx_DrawChargeStorm10`: the
  argument is stored to its home slot (`sw $a0, 0xD8($sp)` in
  `Fx_DrawChargeFire10`) and read again, as in `Fx_DrawFighterEffects`. Each
  computes `gActiveBuffer + i * 2` at the start into an `s16` local. Each ends
  with the same timer code (see "The effect flags"). Start from
  `Fx_DrawAuraMotes` and `Fx_DrawVirtualRing` (`0x800B7C54`).
- `Fx_DrawShotLarge`: 43 `mult` and 14 `div`. The three arguments are all
  stored to their home slots. Start from `Fx_DrawAuraMotes` for the matrix
  part and from the matched mesh helpers for the calls.
- `gFighterModels` is indexed `i * 0x140` (`(i * 5) << 6`).
- The exe calls are prototyped in `src/main/80017E1C.c` and
  `src/job/vs/800B6B44.c`. Their names are measured (2026-12-22, PsyQ object
  signatures, [`sdk.md`](sdk.md)): `RotMatrixZYX` (`0x80034DD0`),
  `ScaleMatrix` (`0x80034460`), `GsGetLw` (`0x800385E0`), `GsGetLs`
  (`0x800388A0`) and `GsSetLsMatrix` (`0x8003682C`). An earlier version of
  this file called `0x80034DD0` `RotMatrix`. That is a different function, at
  `0x80035BA0`.

## Not done

- Phases 0, 2, 3 and 5 are not traced here. `battle-systems.md` has
  them, with the CPU and the subtraction of the specials left.
- The difference between commands 0 and 1.
- What each effect looks like. A capture at each flag would name them.
- No JP compare of the battle rules.
