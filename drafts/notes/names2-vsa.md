# Evidence: vsa (JOB/VS.X, 0x8009E698 to 0x800B93EC)

All 53 functions of this half are visual effects. There is no camera, HUD
or CPU code here. All addresses are US. "Shot" is the flying part of a
special attack. "Strike" is the weapon attack (command 3).

The effect numbers are those of `docs/vs-split.md`:

| Effect | What it is |
|---|---|
| 1, 4, 5 | Shot of Fire, Aqua, Storm (forms 0 to 4) |
| 2 | Charge of a special, frames 0 to 37 |
| 3 | Wait (command 6) |
| 6, then 15, 16, 17 | Hit burst of a special, then the burst of Fire, Aqua, Storm |
| 7, 8 | Burst at the reflector (7 Fire and Aqua, 8 Storm) |
| 9, 10 | Impact and trail of a strike |
| 11, 12, 13 | Charge of form 10: Fire, Aqua, Storm |
| 14 | Dome and ring when a defeated dragon falls |
| 18-20, 21-23, 24-26 | Shot of form 10, of forms 5 to 8, of form 9 (Fire, Aqua, Storm in each) |
| 27 | Two arcs of a critical strike |

## Functions

| Name | US address | Evidence |
|---|---|---|
| `Fx_StartEffects` | `0x8009E698` | read: reads one action value for each fighter from 6 rows (rows 0-2: special of each type, 3: weapon attack, 4: defeat, 5: wait) and the frame count of the action. At fixed frames (0, 10, 37, 47, 50, 74) it sets the 'on' flag of the drawing effects. It clears them when an action stops early. It draws nothing |
| `Fx_ResetState` | `0x8009FAC0` | read: sets the start phases of the particle arrays (`j`, `j * 128`, `j * 1024`) and clears the timers of the effects for both fighters |
| `Fx_DrawFighterEffects` | `0x8009FCE0` | read (structure and most blocks): a chain of 27 `if` blocks. Block `k` draws effect `k` of fighter `i` while its flag is on. `func_800BFFF4` calls it once for each fighter |
| `Fx_ReadUvSingle` | `0x800ABE68` | read: skips one halfword, then copies one texture record (page, clut, four u/v pairs) from the read pointer to one global record. It does not move the pointer past the record |
| `Fx_ReadUvFace` | `0x800ABEF4` | read: copies the texture part of one mesh face (halfwords 4-13 of 26) to entry `n` of the texture record array, and moves the read pointer to the next face |
| `Fx_ReadUv` | `0x800ABF98` | read: copies one texture record of 10 halfwords to entry `n` of the array and moves the read pointer by 10 |
| `Fx_InitReflectBurst` | `0x800AC03C` | read: loads a small mesh and its quads. Only effect 7 draws them. `Fx_StartEffects` starts effect 7 at frame 47 of a Fire or Aqua special against a reflect. Effect 7 grows the mesh at the reflector of the target |
| `Fx_InitReflectBurstStorm` | `0x800AC2C0` | read: the same for the mesh of effect 8, which starts at frame 47 of a Storm special against a reflect |
| `Fx_InitShotPartsMedium` | `0x800AC548` | read: fills 20 quads. Effects 1, 4 and 5 (the shot of each type) draw them only for size class 1 (forms 3 and 4) |
| `Fx_InitWaitParts` | `0x800AC724` | read: fills 50 quads. Only effect 3 draws them. Sequence 3 starts effect 3, and `func_800BC248` starts that sequence with animation 6, which is command 6 (wait) |
| `Fx_InitStrikeSparks` | `0x800AC8FC` | read: fills 4 groups of 16 quads. Only effect 10 (the weapon attack) draws them, from a table of positions for each frame. 'Sparks' is inferred |
| `Fx_InitChargeMeshMedium` | `0x800ACB0C` | read: loads a mesh with shaded quads. Effect 2 (the charge of a special) shrinks it to the origin of the shot for size class 1 |
| `Fx_InitChargeMeshLarge` | `0x800ACD94` | read: the same for size classes 2 and 4 (forms 5 to 9) |
| `Fx_InitChargeRings` | `0x800AD01C` | read: fills 16 quads. Effect 2 draws them as short pieces of a circle that move in to the center |
| `Fx_InitChargeRays` | `0x800AD190` | read: fills 16 quads. Effect 2 draws each one as a thin wedge that starts at the center and turns |
| `Fx_InitFireShotCore` | `0x800AD2E8` | read: fills 8 shaded quads. Only effect 1 (the Fire shot of size classes 0 and 1) draws them, one each frame, as an 8-step picture |
| `Fx_InitStormShotArcs` | `0x800AD4AC` | read: fills 5 pictures of 15 quads and their start angles. Only effect 5 (the Storm shot) draws them, with a different picture each frame. 'Arcs' is inferred |
| `Fx_InitChargeGlow` | `0x800AD738` | read: fills one quad. Effect 2 draws it for a Fire charge. It grows and gets brighter for 37 frames. Aqua and Storm use a quad of their shot parts |
| `Fx_InitFireShotParts` | `0x800AD874` | read: fills 2 pictures of 50 quads. The Fire shot (effect 1) draws them for size class 0. The impact of a weapon attack (effect 9) uses them too |
| `Fx_InitAquaShotParts` | `0x800ADA1C` | read: fills 2 pictures of 50 quads, only for a dragon of type Aqua. Effect 4 (the Aqua shot) and the charge draw them |
| `Fx_InitStormShotParts` | `0x800ADBC4` | read: fills 2 pictures of `n` quads, only for a dragon of type Storm. Effect 5 (the Storm shot) and the charge draw them |
| `Fx_InitStrikeTrailSmall` | `0x800ADD90` | read: fills 5 quads. Effect 10 (the weapon attack) draws them for size class 0, from the weapon of the attacker toward the target |
| `Fx_InitStrikeTrailLarge` | `0x800ADED4` | read: the same 5 quads for all other size classes |
| `Fx_InitHitBurst` | `0x800AE018` | read: fills 8 pictures of 6 quads. Only effect 6 draws them. It starts at frame 50 of a special that is not evaded, or at frame 74 when the special comes back from a reflect |
| `Fx_InitChargeFire10` | `0x800AE240` | read: gives memory to the 40 and 30 quads that `Fx_DrawChargeFire10` draws. `Fx_BuildPrims` calls it only for form 10 and type Fire |
| `Fx_InitChargeAqua10` | `0x800AE380` | read: makes the two rings and the quads that `Fx_DrawChargeAqua10` draws. Only for form 10 and type Aqua |
| `Fx_InitChargeStorm10` | `0x800AE5E4` | read: makes the spiral strip, the ring and the quads that `Fx_DrawChargeStorm10` draws. Only for form 10 and type Storm |
| `Fx_InitShotRings` | `0x800AE9E0` | read: makes a ring of 16 points and 3 sets of 16 quads. `Fx_DrawShotLarge` draws them as rings that open along the path of the shot |
| `Fx_InitShotFireLarge` | `0x800AEB04` | read: loads the mesh, rings and quads of effect 21. Only for size class 2 (forms 5 to 8) and type Fire |
| `Fx_InitShotAquaLarge` | `0x800AEE30` | read: the same for effect 22, type Aqua |
| `Fx_InitShotStormLarge` | `0x800AF0EC` | read: the same for effect 23, type Storm. It also makes a round mesh of 65 points in code |
| `Fx_InitShotFire10` | `0x800AF640` | read: loads the head mesh and the beam mesh of effect 18. Only for form 10 and type Fire |
| `Fx_InitShotAqua10` | `0x800AF8DC` | read: the same for effect 19, type Aqua |
| `Fx_InitShotStorm10` | `0x800AFB78` | read: the same for effect 20, type Storm, with 27 more quads |
| `Fx_InitDefeatDome` | `0x800AFE8C` | read: makes a half sphere of 33 points with radius 3000, and a ring. Only effect 14 draws them. Effect 14 runs when the fall animation (8) of a fighter reaches the frame of its form |
| `Fx_InitShotStorm9` | `0x800B05DC` | read: fills the 32 and 4 quads of effect 26. Only for form 9 and type Storm |
| `Fx_DrawRing8` | `0x800B06F4` | read: projects 16 points and draws a closed strip of 8 quads in one colour |
| `Fx_DrawRing16` | `0x800B0918` | read: the same with 32 points and 16 quads |
| `Fx_LoadMeshShaded` | `0x800B0B68` | read: reads points, triangles and quads from file data and makes `POLY_GT3` and `POLY_GT4` (a colour for each corner) |
| `Fx_LoadMeshFlat` | `0x800B0E98` | read: the same with `POLY_FT3` and `POLY_FT4` (one colour) |
| `Fx_DrawMeshFlat` | `0x800B1114` | read: projects the points and draws the triangles and quads of `Fx_LoadMeshFlat` in one colour |
| `Fx_DrawBeamMesh` | `0x800B15B4` | read: draws a shaded mesh. It moves 5 of each 6 points back by a length, so the mesh becomes as long as the shot. The last quad of each 5 fades to black |
| `Fx_DrawChargeFire10` | `0x800B1B58` | read: effect 11. Effect 2 (the charge) hands over to it for form 10 and type Fire. For 37 frames, at the ground point of the fighter: up to 5 rings that open, and 30 thin quads that go up |
| `Fx_DrawChargeAqua10` | `0x800B278C` | read: effect 12, the same for type Aqua: one ring that turns, two rings that open, and 10 upright quads that turn around the fighter |
| `Fx_DrawChargeStorm10` | `0x800B31A0` | read: effect 13, the same for type Storm: spiral strips, upright quads with a 5-step picture, and two rings |
| `Fx_DrawShotLarge` | `0x800B4364` | read: effects 18 to 26, the shot of a special for forms 5 to 10. `n` is a row of type: 0-2 form 10, 3-5 forms 5 to 8, 6-8 form 9. It turns the shot to the target, and value 2 sends it back to the attacker |
| `Fx_DrawAuraMotes` | `0x800B6B44` | read: effect of a form 10 dragon in a calm animation. 16 small squares start at a random place near the fighter and rise, with 4 fading copies each. The texture is from the type |
| `Fx_DrawCriticalArcs` | `0x800B7264` | read: effect 27, two arcs of almost half a circle (one upright, one level) that open for 25 frames at the hit point. `Fx_StartEffects` starts it at frame 10 of a weapon attack, on the target, only when the hit is critical |
| `Fx_CycleColor` | `0x800B7AFC` | read: makes a colour from an angle. The colour goes around three basic colours, each between 40 and about 82 |
| `Fx_DrawVirtualRing` | `0x800B7C54` | read: draws a wall of 8 quads in changing colours and a disc of 15 triangles around the feet of fighter 1. It runs only when `gVirtualBattle` is set |
| `Fx_BuildPrims` | `0x800B82C0` | read: sorts the form of each dragon into a size class, keeps its type, and calls the `Fx_Init...` functions that the class and the type need. Each one takes memory from `gFxPrimAlloc` |
| `Fx_Init` | `0x800B9308` | read: clears the 30 'on' flags and sets the 30 'done' flags of both fighters, clears five of the six action rows, then calls `Fx_BuildPrims`. The battle setup calls it |
| `Fx_MakeRingLevel` | `0x800B93EC` | read: makes the points of a closed strip around the y axis: radius 1 at height `y`, radius 2 at height 0, `n` steps |

## Globals (JOB/VS.X)

| Name | US address | Evidence |
|---|---|---|
| `gFxOn` | `0x800ED6A0` | read: `s16 [30][2]`, by effect and fighter. A drawing block runs while its value is not 0. The value also gives a kind that depends on the effect (for a shot: 1 normal, 2 comes back from a reflect, 4 stops at the reflector) |
| `gFxDone` | `0x800EB878` | read: `s16 [30][2]`. Each effect writes 1 at its end, and `Fx_StartEffects` waits for it |
| `gFxAction` | `0x800EC0C8` | read: `s16 [6][2]`. The sequence functions (`func_800C32E8` and the next three) write the action, and `Fx_StartEffects` clears it when the effects are done |
| `gFxActionPrev` | `0x800EC100` | read: the copy that `Fx_StartEffects` keeps, to see that an action was stopped |
| `gFxFrame` | `0x800EC0FC` | read: `func_800C3218` adds 1 each frame for each fighter with a sequence, and a sequence sets it to 0 at its start |
| `gFxSizeClass` | `0x800ECF30` | read: 0 forms 0-2, 1 forms 3-4, 2 forms 5-8, 3 form 10, 4 form 9 |
| `gFxType` | `0x800EC0F8` | read: copy of the dragon type (0 Fire, 1 Aqua, 2 Storm) |
| `gFxHitScale` | `0x800EC888` | read: 0, `0x100` or `0x200` from the size class. `Fx_StartEffects` adds it to the value of the hit burst, and the burst uses it as a size |
| `gFxPaused` | `0x800EDAD0` | read: bit 20 of the battle flags. No effect timer moves while it is not 0 (US only) |
| `gFxPrimAlloc` | `0x800C9334` | read: the next free byte of the primitive memory. It starts at `0x800CB870` |
| `gFxReadPtr` | `0x800EB8F4` | read: the read pointer into the effect file for the `Fx_Init...` functions and the mesh effects |
| `gFxCritical` | `0x800ED3B0` | read: 1 while the action is a critical weapon attack (action value 3) |
| `gFxChargeTimer` | `0x800ECF78` | read: the frame count of the charge, effects 2, 11, 12 and 13 |
| `gFxAuraType` | `0x800C474C` | read: 0 for no aura, else type + 1. `func_800BFFF4` sets it |
| `gVirtualBattle` | `0x800EC05E` | inferred: 1 when `gBattleCtx[2]` is 4 and `[3]` is 3. `Training_Run` stores these two values, and `docs/training.md` infers that they mark the virtual battle. The code hides one model part of fighter 1 and draws a ring |

## Exe globals seen from this lane

| Name | US address | Evidence |
|---|---|---|
| `gModelShotPos` | `0x8008BB00` | read: `Model_PoseAndDraw` reads one point for each fighter and frame from the model file. All charges and shots start there |
| `gModelHitPos` | `0x8008C8A0` | read: a second point of the same kind. Shots, weapon attacks and hit bursts end there |
| `gModelGroundPos` | `0x8008D6A0` | read: x and z from the model file, with y always 0. Effects at the feet use it |
| `gModelWeaponPos` | `0x8008D6B0` | read: the position of model part 0. `func_800BF9E8` puts the weapon model there, and the strike trail starts there |
| `gModelReflectorPos` | `0x8008BAC8` | read: the position of model part 2 (x negated). `func_800BF9E8` puts the reflector model there, and a reflected shot turns there |

## Unclear

No function is without a name. These are the points where the code gives
the job but not the look. An answer can make a name better.

1. **The virtual battle ring.** `0x800B7C54`, `0x800B7AFC`,
   `D_800EC05E`. A low wall in changing colours and a disc are around the
   feet of the opponent, and one part of its model is hidden. The code
   does this only for division 4, rank 3, which `Training_Run` sets.
   QUESTION: In the Training Center, is there a practice battle in which
   the opponent stands on a glowing, colour-changing ring, as a hologram?
   What does the game call that battle?
2. **The defeat dome.** `0x800AFE8C`, effect 14. A half sphere and a flat
   ring grow from the ground under a fighter for 48 frames. It starts at a
   fixed frame of the fall animation, and the frame depends on the species
   and the form. QUESTION: When a dragon loses, does a dust cloud or a
   shock wave open when its body hits the ground, or does the dragon
   explode in a ball of light?
3. **The wait effect.** `0x800AC724`, effect 3. Up to 50 small sprites
   start at points on the dragon's body and move for about 40 frames. A
   wait with no damage also adds 10 to the attack bonus. QUESTION: When a
   dragon waits, does it look as if it gathers power (sparks on the body),
   and what does the manual call this command?
4. **The strike sparks.** `0x800AC8FC`, `0x800ADD90`, `0x800ADED4`, effect
   10. Five long quads go from the weapon to the target in 12 frames, with
   small quads near the front. On a critical hit the colours change each
   frame. QUESTION: What do you see in a normal weapon attack: a slash of
   light, a thrown weapon, or a shock wave? Do the weapons differ?
5. **The special attack of each type.** `0x800AD2E8`, `0x800AD4AC`,
   `0x800AE380`, `0x800AE5E4`, `0x800B278C`, `0x800B31A0`, `0x800B4364`.
   The code gives the type and the form, but not the picture. QUESTION:
   What does the special of an Aqua and of a Storm dragon look like (a
   ball, a beam, a tornado, lightning)? Do the last two forms (9 and 10)
   have a different special?
6. **The form 10 aura.** `0x800B6B44`. Small squares rise near a form 10
   dragon when it stands still. QUESTION: Does the best form of a dragon
   have small rising lights near it in battle?

## Notes

- The proposed VS names in `battle-systems.md` are all in the other half,
  except the text on effect 27. The writer of effect 27 is now found:
  `func_8009E698`, on a critical strike.
- `battle-systems.md` calls bits `0x200` and `0x400` of `D_800EDC00` a
  knock-back. `func_800BB920` sets them when the target **evades**.
  `battle.md` is correct. `Fx_StartEffects` does not start the hit burst
  when the bit of the target is set.
- `battle.md` says that the count in `D_800EC0FC` is not read. It is the
  frame of the running sequence (`func_800C3218`).
- `battle-systems.md` does not say what sequences 2 and 3 are. Sequence 2
  is the fall of a defeated fighter (`func_800BD118`, animation 8).
  Sequence 3 is the wait (`func_800BC248`, animation 6).
- `vs-split.md` "three sizes of three effects" (18 to 26) is confirmed,
  with the order in the table above.
- At the end of a reflected Aqua special, `func_8009E698` stores 1 to the
  action. The Fire and Storm branches store 0. **guess**: an error in the
  original source. By reading, the action then ends one frame later.
- `func_800B9308` clears action rows 0 to 4 only. Row 5 stays.
- For lane vsb: `func_800B9518` is the twin of `Fx_MakeRingLevel`, with the
  strip around the z axis. I suggest `Fx_MakeRingUpright`. For the four
  sequence functions I suggest names on "strike", "special", "defeat" and
  "wait".
- `D_800EE5B8` (fighter values) is also used by `src/main/80017104.c`
  (exe). A `vs` rename does not change that file, so give it an `exe` line.
- `Fx_Init` ignores its first argument.
- I did not read all lines of `0x8009FCE0`: parts of effects 1, 4, 5 and
  10 are near copies and I compared only their start and end.
