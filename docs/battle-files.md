# The battle files

Status: **measured** 2026-12-25 on both discs with `tools/battle_files.py`, and read in the matched C.
Offsets are in the unpacked block. Function addresses are US (`JOB/VS.X`), if the text does not say more.

The files of `CD/` hold the dragons, the weapons, the reflectors, the arenas and the effects of a
battle. This page says what each block is. The bytes are game data: the catalog and the blocks go to
`build/`, and git does not hold them.

```
python tools/battle_files.py "inputs/discs/Dragon Seeds (USA).cue" --out build/battle/us.json
```

The tool reads each block with the rules below. It stops if a rule points out of the block, if
two parts overlap, or if a byte is left that no rule explains. It finishes with no such stop on the two discs (3 seconds each). So the
rules explain all bytes of the motion blocks and of the effects block.

| Kind | US blocks | US different | JP blocks | JP different |
|---|---|---|---|---|
| `motion` | 144 | 80 | 144 | 80 |
| `motion-old` | 5 | 5 | 5 | 5 |
| `effects` | 144 | 1 | 144 | 1 |
| `empty` | 5 | 1 | 5 | 1 |
| `tmd` | 292 | 289 | 292 | 289 |
| `tim` | 2456 | 1506 | 2452 | 1497 |

`tim` and `tmd` include the files of `DT/`. The motion and effects blocks are the same on the two discs.

## An archive

An archive is a count, then one offset for each entry. Each entry is an LZSS block: the size of the
**packed** bytes, then the stream (`Lzss_DecodeAll`, `src/main/80016E48.c`). A file is an archive, or it is one
TIM or one TMD with no packing (`EFFE.TMD`).

| Files | Entries |
|---|---|
| `CD/D?/*.DAT` (149) | One dragon form: the model (TMD), the motion, the effects, then TIM pictures |
| `CD/WP.DAT` | 50 inner archives, one for each weapon: 2 TMD models. The first is model part 1, and the second is part 0 |
| `CD/RF.DAT` | 39 inner archives, one for each reflector: 1 TMD model and 0 to 3 TIM pictures |
| `CD/EC.DAT`, `CD/EF/EF.DAT`, `CD/BG/BG1.DAT` to `BG4.DAT` | TIM pictures only |
| `CD/EF/EFFE.TMD` | 7 models of the effects |

A weapon or reflector number of the save is two times the entry, plus 0 or 1.

So the 298 blocks that had no name are 149 motion blocks, 144 copies of one effects block, and 5 blocks of
10 zero bytes. The 89 entries that were not unpacked are the inner archives of the gear.

`gBattleDragonFiles` also names files in the folders `DE` and `DH`. The discs do not have these folders. The
rows are those of species 4 and 7, and `gBreedSpeciesIdOffsets` never gives these numbers.

## The motion block

It holds the animations of one form. `Battle_Load` puts it in `gFighterMotionData`. `Fighter_SetAnim`,
`Model_PoseAndDraw` (`0x80017104`, exe) and `Cam_Update` read it. The 144 blocks have 80 different contents: a form
of species 10 to 19 (`M*` files) uses the motion of the plain form.

There are 12 animations. Each track below has one entry for each frame of its animation.

| Number | Animation |
|---|---|
| 0 | Idle |
| 1, 2 | Advance, retreat |
| 3, 11 | Attack with the weapon. The game picks one at random |
| 4 | Special attack |
| 5 | Reflect |
| 6 | Wait |
| 7, 10 | Hit. The game picks one at random |
| 8 | Fall |
| 9 | Win. It uses the data of animation 3 |

The names come from the calls of `Fighter_SetAnim` (**inferred** for idle and wait).

The block starts with words of 4 bytes. `a` is the animation, `N` is the number of chains (word `0x25` plus 1),
and `T` is `2 * N`.

| Word | What it is | Bytes for each frame |
|---|---|---|
| `2a`, `2a + 1` | The rotations: offset, and the number of frames of the animation | 6 for each rotation |
| `0x18 + a` | The body track. The camera uses its height | 6 |
| `0x24` | The offset of a table of 12 offsets: the root, rotation and place | 12 |
| `0x25` | The number of chain tables less 1. -1 is none | |
| `0x26 + 2j` | The offset of a table of 12 offsets for chain `j`. The next word is a link: -1 at the end | 6 |
| `T + 0x26`, `T + 0x27` | The joint list: its offset and its count. It is the number of rotations (2 bytes), then 12 bytes for each joint | |
| `T + 0x28 + a` | The place on the ground, x and z | 4 |
| `T + 0x34 + a` | The place where a shot starts | 6 |
| `T + 0x40 + a` | The place of a hit | 6 |
| `T + 0x4C` | The number of extra points | |
| `T + 0x4D + 12i + a` | The track of extra point `i`. The effects of `0x8009FCE0` read these | 6 |

- After the last hit track, the block has the number of extra points again (4 bytes). No code was found that reads it.
- **One special case.** `CD/DJ/M.DAT` and `CD/DJ/MM.DAT` have four more tracks at `0x251E2`, for joints 0, 2, 15 and
  18 in animation 8. `Model_PoseAndDraw` has this address as a number in its code.

## The older motion block

Five files have an older form of the motion block: `OFA`, `OJA` and `OPA1` in `DA`, `OFB` in `DC`, and `OFA` in
`DD`. It has 10 animations, and all of them use the data of one. Its
ground track has 6 bytes for each frame, and it has no extra points. Its effects entry is 10 zero bytes. In
`OJA`, the three point tracks have the same offset. The last 672 bytes have the size of two such tracks, and
no offset goes to them.

No table of file names and no C has the names of these files. So the game does not load them
(**inferred**: files that stayed from the development).

## The effects block

The 144 dragon files have the same effects block (44,506 bytes). `Battle_Load` unpacks it to `0x801A2000`, from the
file of player 1 only. It starts with 10 zero bytes, then it has 50 parts with no space between them.

- **Pictures:** a count, 0, then 10 halfwords for each picture: the palette, the texture page and 8 texture
  coordinates.
- **A mesh:** the vertices (3 halfwords each), the triangles (20 halfwords each), 0, the quads (26 halfwords each),
  and 0. A count comes before each list.

`ChargeGlow` and the two `StrikeTrail` functions start 2 bytes later, after the count.

| Offset | Size | What it is | Function in `src/job/vs/` that reads it |
|---|---|---|---|
| `0xA` | 164 | pictures: 8 | `Fx_InitHitBurst` |
| `0xAE` | 164 | pictures: 8 | `Fx_InitShotPartsMedium`, `Fx_InitWaitParts` |
| `0x152` | 752 | mesh: 17 vertices, 16 triangles, 0 quads | No code found |
| `0x442` | 1034 | mesh: 32 vertices, 0 triangles, 16 quads | `ChargeMeshMedium` |
| `0x84C` | 24 | pictures: 1 | `StrikeSparks` |
| `0x864` | 24 | pictures: 1 | `StrikeSparks` |
| `0x87C` | 24 | pictures: 1 | `StrikeSparks` |
| `0x894` | 24 | pictures: 1 | `StrikeSparks` |
| `0x8AC` | 24 | pictures: 1 | `ChargeRings` |
| `0x8C4` | 24 | pictures: 1 | No code found |
| `0x8DC` | 164 | pictures: 8 | `FireShotCore` |
| `0x980` | 24 | pictures: 1 | `StormShotArcs` |
| `0x998` | 24 | pictures: 1 | `StormShotArcs` |
| `0x9B0` | 24 | pictures: 1 | `StormShotArcs` |
| `0x9C8` | 24 | pictures: 1 | `StormShotArcs` |
| `0x9E0` | 24 | pictures: 1 | `StormShotArcs` |
| `0x9F8` | 1034 | mesh: 32 vertices, 0 triangles, 16 quads | `ReflectBurst` |
| `0xE02` | 1034 | mesh: 32 vertices, 0 triangles, 16 quads | `ReflectBurstStorm` |
| `0x120C` | 24 | pictures: 1 | `ChargeGlow` |
| `0x1224` | 498 | mesh: 16 vertices, 2 triangles, 6 quads | No code found |
| `0x1416` | 24 | pictures: 1 | `ChargeRays` |
| `0x142E` | 1034 | mesh: 32 vertices, 0 triangles, 16 quads | `ChargeMeshLarge` |
| `0x1838` | 24 | pictures: 1 | No code found |
| `0x1850` | 24 | pictures: 1 | `FireShotParts` |
| `0x1868` | 24 | pictures: 1 | `FireShotParts` |
| `0x1880` | 24 | pictures: 1 | `AquaShotParts` |
| `0x1898` | 24 | pictures: 1 | `AquaShotParts` |
| `0x18B0` | 24 | pictures: 1 | `StormShotParts` |
| `0x18C8` | 24 | pictures: 1 | `StormShotParts` |
| `0x18E0` | 24 | pictures: 1 | No code found |
| `0x18F8` | 164 | pictures: 8 | No code found |
| `0x199C` | 164 | pictures: 8 | No code found |
| `0x1A40` | 24 | pictures: 1 | `StrikeTrailSmall` |
| `0x1A58` | 24 | pictures: 1 | `StrikeTrailLarge` |
| `0x1A70` | 1174 | mesh: 18 vertices, 16 triangles, 8 quads | No code found |
| `0x1F06` | 3494 | mesh: 58 vertices, 16 triangles, 48 quads | `ShotFire10` |
| `0x2CAC` | 3494 | mesh: 58 vertices, 16 triangles, 48 quads | `ShotFireLarge` |
| `0x3A52` | 5392 | mesh: 97 vertices, 16 triangles, 80 quads | `ShotFire10` |
| `0x4F62` | 3494 | mesh: 58 vertices, 16 triangles, 48 quads | `ShotAqua10` |
| `0x5D08` | 2774 | mesh: 34 vertices, 64 triangles, 0 quads | `ShotAquaLarge` |
| `0x67DE` | 5392 | mesh: 97 vertices, 16 triangles, 80 quads | `ShotAqua10` |
| `0x7CEE` | 3494 | mesh: 58 vertices, 16 triangles, 48 quads | `ShotStormLarge` |
| `0x8A94` | 5392 | mesh: 97 vertices, 16 triangles, 80 quads | `ShotStorm10` |
| `0x9FA4` | 3494 | mesh: 58 vertices, 16 triangles, 48 quads | `ShotStorm10` |
| `0xAD4A` | 24 | pictures: 1 | No code found |
| `0xAD62` | 24 | pictures: 1 | No code found |
| `0xAD7A` | 24 | pictures: 1 | No code found |
| `0xAD92` | 24 | pictures: 1 | No code found |
| `0xADAA` | 24 | pictures: 1 | No code found |
| `0xADC2` | 24 | pictures: 1 | No code found |

14 parts have no reader in the matched C. The search was for the offsets in the code, so a
computed offset would not show.
