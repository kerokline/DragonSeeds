# The PsyQ library in the boot exe

Status: **measured** 2026-12-22 on both discs, unless a line says
**inferred**. US is `SLUS_007.34` and JP is `SLPS_015.14`. After the split
and the names, `make` and `make VERSION=jp` rebuild all 16 images to their
retail SHA-1.

The library functions stay asm on PS1 (owner, 2026-12-22). The native build
replaces them with a platform layer ([`PLAN.md`](PLAN.md)). This file tells
what the library is, and what the platform layer must supply.

## Result

| | US | JP |
|---|---|---|
| SDK | PsyQ 4.3 | PsyQ 4.2 |
| Library range | `0x8001E2E0`-`0x80051090` | `0x8001C4B8`-`0x8004F598` |
| Library objects | 416 | 415 |
| Functions | 926 | 918 |
| Functions with a PsyQ name | 773 | 772 |
| Static functions, no public name | 153 | 146 |
| Library functions that the game code calls | 185 | 185 |

- The names are in `config/symbol_addrs.us.txt` and
  `config/symbol_addrs.jp.txt`. A function has the same name on both discs.
- Each object is one subsegment in the splat config of the exe, with its
  library and object name (`psyq/libgpu/sys`). splat writes one asm file
  for each one.
- A full build with one subsegment for each object took 144 seconds on US.
  With one subsegment for the library it took 96 to 109 seconds.

## How the names were measured

`tools/psyq.py` compares the exe with the object signatures of
[psx_psyq_signatures](https://github.com/lab313ru/psx_psyq_signatures),
commit `e9e46e7e133ef275a79bfce650924f98edb086bc`. A signature has the bytes
of one object, with the relocated fields masked, and the public names. The US
disc uses the folder `430`, and the JP disc uses `420`. The signature
repository states no license. Keep it out of this repo.

```sh
git clone https://github.com/lab313ru/psx_psyq_signatures build/psyq-sig
git -C build/psyq-sig checkout e9e46e7e133ef275a79bfce650924f98edb086bc
python3 tools/psyq.py --sig build/psyq-sig check
```

`check` compares the two symbol files and the two splat configs with the
signatures. It printed `ok` for the measurement in this file. The other
commands of the tool write the symbol lines and the subsegment lines.

The signatures cover each byte of the library range on both discs, with no
hole and no overlap. The start and the end of an object are the start and the
end of its signature.

**Cross-check.** [`config/pairs.txt`](../config/pairs.txt) pairs 891 library
functions by their code, and it does not use the names. The two signature
sets are independent. 751 pairs have the same name on both discs, and 140
pairs have no public name on both discs. No pair has two different names.
The three `call` pairs with very different bodies are correct. They are
`SsSeqSetCrescendo` (US `0x8001FB50`), `SsSeqSetDecrescendo` (US
`0x8001FD14`) and `_spu_note2pitch` (US `0x80025F80`).

### Objects with the same signature

Some objects differ only in a masked field, so more than one object fits at
one place. This is the evidence for each choice. It is the same on both
discs.

| Function | US address | Other candidates | Evidence |
|---|---|---|---|
| `SpuInit` | `0x80020020` | `SsUtReverbOff` | It calls `_SpuInit` |
| `SsInit` (JP only) | JP `0x8001E158` | `SsInitHot` | It calls `SpuInit`. The US signature has one candidate |
| `SsQuit` | `0x800235D0` | `GsSetProjection`, `SsSetNoiseOff`, two C++ operators | It calls `SpuQuit` |
| `SsUtReverbOff`, `SsUtReverbOn` | `0x80027110`, `0x80027130` | `SpuInit`, `SpuInitHot` | They call `SpuSetReverb` |
| `SpuWrite` | `0x8002BA00` | `SpuRead` | It calls `_spu_Fw` |
| `GsSetProjection` | `0x800372F0` | The same as for `SsQuit` | It calls `SetGeomScreen` |
| `GsDrawOt` | `0x800379E0` | `GsDrawOtIO` | It calls `DrawOTag` |
| `GsTMDdivF3L`, `GsTMDdivG3L`, `GsTMDdivTG3L` | `0x8003CA00`, `0x8003E0D0`, `0x8003EA50` | The `LFG` function of each | They call `RotAverageNclipColorCol3`, which has no fog |
| `GsTMDdivF3LFG`, `GsTMDdivG3LFG`, `GsTMDdivTG3LFG` | `0x8003CD30`, `0x8003E310`, `0x8003ECD0` | The `L` function of each | They call a `RotAverageNclipColorDpq3` function, which has fog |
| `GsSetWorkBase` | `0x80037EB0` | `GsSetNearClip`, `GsSetFarClip` | It sets `GsOUT_PACKET_P`. The `GsSort` functions read the packet address from there |
| `GsSortObject4` | `0x80039020` | `GsSortObject4J` | Its function table (`0x80059C0C`) has the draw functions at link time. **inferred**: the `J` function uses a table that the program fills |
| `__nesf2` | `0x8001F690` | `__eqsf2` | The matched C of SM uses it, and the compiler writes this name for `!=` |
| `_SsSetNrpnVabAttr15`, `17`, `18`, `19` | `0x80022940`, `0x800229A0`, `0x800229D0`, `0x80022A00` | The four are the same | **inferred** from the order. 0 to 14 come before them in order, and 16 has its own signature at its place |
| `GsSetRefView2` | `0x80037F40` | `GsSetRefViewUnit` | **inferred** from the order of the objects in LIBGS (`GS_127`, `GS_131`, `GS_133`) |

Two functions have one name but two possible libraries:

- `_bu_init` (US `0x80049AC0`) is in LIBAPI and in LIBCARD. The config uses
  LIBAPI. This choice has no proof.
- `memmove` (US `0x8004B350`) is in LIBC and in LIBC2. The config uses LIBC2,
  because all other C functions here are from LIBC2 (**inferred**).

## The libraries

The first address is the first object of the library. The linker put the
objects in the order that the program needs them. So the objects of LIBSND
and LIBSPU are mixed, and those of LIBGS and LIBGTE are too.

| Library | First address US | First address JP | Objects US | Objects JP | Functions US | Functions JP | Named US | Named JP |
|---|---|---|---|---|---|---|---|---|
| LIBMATH | `0x8001E2E0` | `0x8001C4B8` | 20 | 20 | 21 | 21 | 21 | 21 |
| LIBSND | `0x8001F8E0` | `0x8001DAB8` | 104 | 104 | 147 | 146 | 141 | 141 |
| LIBSPU | `0x80020020` | `0x8001E188` | 28 | 28 | 45 | 46 | 42 | 43 |
| LIBSN | `0x8002BBD0` | `0x8002A4B8` | 1 | 1 | 3 | 3 | 3 | 3 |
| LIBETC | `0x8002BD50` | `0x8002A638` | 5 | 5 | 28 | 28 | 15 | 15 |
| LIBCD | `0x8002CA10` | `0x8002B2F8` | 16 | 15 | 71 | 66 | 54 | 53 |
| LIBDS | `0x80030B70` | `0x8002F308` | 8 | 8 | 91 | 88 | 64 | 63 |
| LIBGTE | `0x800340D0` | `0x800326C8` | 90 | 90 | 159 | 159 | 151 | 151 |
| LIBGS | `0x800351E0` | `0x800337D8` | 47 | 47 | 66 | 66 | 59 | 59 |
| LIBGPU | `0x80045BD0` | `0x800441C8` | 14 | 14 | 81 | 81 | 54 | 54 |
| LIBAPI | `0x80049AC0` | `0x800480B8` | 39 | 39 | 55 | 55 | 50 | 50 |
| LIBC2 | `0x80049AD0` | `0x800480C8` | 23 | 23 | 29 | 29 | 29 | 29 |
| LIBMCRD | `0x8004B790` | `0x80049D88` | 3 | 3 | 49 | 49 | 40 | 40 |
| LIBCARD | `0x8004D100` | `0x8004B778` | 11 | 11 | 17 | 17 | 15 | 15 |
| LIBPAD | `0x8004E3E0` | `0x8004CA58` | 7 | 7 | 64 | 64 | 35 | 35 |
| All |  |  | 416 | 415 | 926 | 918 | 773 | 772 |

## What has no name

- **Static functions**: 153 on US and 146 on JP. The signature shows where
  the public names of an object are. These functions have none, so they keep
  the splat name `func_` and the address on their own disc. Most are in
  LIBPAD, LIBGPU, LIBDS, LIBCD and LIBETC. Use `config/pairs.txt` to find the
  twin.
- **Data**: the signatures have the code only. So the library data, the
  read-only data and the BSS are not split by object, and have no names.

The eight `RCpoly` functions have two public names each. `RCpolyF3A` is a
second entry, 8 bytes after `RCpolyF3`, and the same is true for the others.
The symbol files name both entries. The two are one function.

### Corrections to the split

The symbol files correct each place where splat was wrong
([`discs.md`](discs.md), "The SDK count"). `SPLIT_FIXES` in
`tools/progress.py` is empty now. The counts of functions and bytes did not
change.

- The eight `RCpoly` functions, `GPU_cw` and `StopCARD2` have a size. The
  size of `StopCARD2` gives the first routine of LIBCARD `PATCH.OBJ` its own
  function (US `0x8004DD20`, JP `0x8004C398`).
- Three `_jp` names that cut JP functions are removed.
- Two tables of instructions have the type `u32`, so splat writes them as
  data: US `0x80037CBC` (JP `0x800362B4`) and US `0x8004DD90` (JP
  `0x8004C408`).

## Functions with no pair

35 US functions and 27 JP functions have no pair in `config/pairs.txt`. The
names explain them. PsyQ 4.3 changed the code of these objects.

- **19 functions are on both discs with the same name.** Their code is too
  different for `pairs.py`:
  - LIBSND: `_SsSndSetCres`, `SsSepSetCrescendo`, `_SsSndSetDecres`,
    `SsSepSetDecrescendo`, `_SsSndCrescendo`, `_SsSndSetVolData`,
    `_SsVmDoAllocate`, `note2pitch`, `note2pitch2`, `SsPitchFromNote`,
    `SsVabOpenHeadSticky`, `SsVabFakeHead`
  - LIBSPU: `_spu_pitch2note`
  - LIBCD: `CdReadBreak`, `CdReadCallback`, `CdReadMode`
  - LIBDS: `DsReadBreak`
  - LIBMCRD: `MemCardReadData`, `MemCardWriteData`
- **3 named functions are on US only**: `CdInit`, `DS_cw_system` and
  `_SsVabOpenHeadWithMode`.
- **2 named functions are on JP only**: `_SsSndDecrescendo` and `_spu_2pitch`.
- **13 US and 6 JP functions are static.** They are in these objects:

  | Object | US | JP |
  |---|---|---|
  | LIBCD `EVENT` | 4 | 0 |
  | LIBDS `DSSYS_1` | 3 | 2 |
  | LIBDS `DSREAD` | 1 | 0 |
  | LIBMCRD `LIBMCRD` | 2 | 2 |
  | LIBSND `VS_VH` | 1 | 1 |
  | LIBSND `VS_VH2` | 1 | 0 |
  | LIBPAD `PADSEQD` | 1 | 1 |

Three objects are on one disc only. `LIBCD:EVENT` (`CdInit`) and
`LIBSND:VS_VH2` (`SsVabOpenHead`) are on US. `LIBSND:DECRES`
(`_SsSndDecrescendo`) is on JP. On JP, `SsVabOpenHead` is in
`LIBSND:VS_VH`.

## What the game code calls (US)

The platform layer must supply these functions. The game code calls
185 library functions at 1,806 places. The JP game code calls
the same 185 functions, at 1,750 places.

`python3 tools/psyq.py calls` writes the list. It reads the relocations of
each linked object that is not library code. It also counts the `jal`
instructions to the library in each linked image, and the two counts are
equal for all eight images. A call that only the other disc makes is not in
the count. The game code never takes the address of a library function.

| Library | Functions called | Calls |
|---|---|---|
| LIBAPI | 8 | 23 |
| LIBC2 | 13 | 194 |
| LIBCD | 15 | 29 |
| LIBDS | 12 | 24 |
| LIBETC | 3 | 10 |
| LIBGPU | 23 | 189 |
| LIBGS | 34 | 898 |
| LIBGTE | 17 | 170 |
| LIBMATH | 14 | 198 |
| LIBMCRD | 11 | 18 |
| LIBPAD | 6 | 6 |
| LIBSN | 1 | 1 |
| LIBSND | 28 | 46 |

The LIBMATH functions are the float helpers. The compiler writes these calls
for `float` and `double` code, so a native compiler does not need them.

The next columns are the number of calls in each image. The overlays are
`JOB/*.X`.

| Library | Function | Address | Calls | exe | CM | DM | O1 | SM | TM | VM | VS |
|---|---|---|---|---|---|---|---|---|---|---|---|
| LIBAPI | `_bu_init` | `0x80049AC0` | 1 | 1 |  |  |  |  |  |  |  |
| LIBAPI | `EnterCriticalSection` | `0x8004B590` | 1 | 1 |  |  |  |  |  |  |  |
| LIBAPI | `ExitCriticalSection` | `0x8004B5A0` | 1 | 1 |  |  |  |  |  |  |  |
| LIBAPI | `open` | `0x8004B5B0` | 6 | 6 |  |  |  |  |  |  |  |
| LIBAPI | `lseek` | `0x8004B5C0` | 2 | 2 |  |  |  |  |  |  |  |
| LIBAPI | `read` | `0x8004B5D0` | 4 | 4 |  |  |  |  |  |  |  |
| LIBAPI | `write` | `0x8004B5E0` | 2 | 2 |  |  |  |  |  |  |  |
| LIBAPI | `close` | `0x8004B5F0` | 6 | 6 |  |  |  |  |  |  |  |
| LIBC2 | `atoi` | `0x80049AD0` | 2 |  | 1 |  |  | 1 |  |  |  |
| LIBC2 | `bcopy` | `0x80049C20` | 4 | 4 |  |  |  |  |  |  |  |
| LIBC2 | `bzero` | `0x80049C60` | 4 |  |  | 1 |  | 1 | 1 | 1 |  |
| LIBC2 | `memset` | `0x80049D40` | 1 |  |  |  |  |  |  |  | 1 |
| LIBC2 | `rand` | `0x80049D70` | 23 |  |  |  |  |  |  |  | 23 |
| LIBC2 | `strcat` | `0x80049DB0` | 16 | 9 |  |  |  | 5 | 1 | 1 |  |
| LIBC2 | `strcmp` | `0x80049E60` | 1 | 1 |  |  |  |  |  |  |  |
| LIBC2 | `strcpy` | `0x80049ED0` | 33 | 5 |  | 6 |  | 8 | 7 | 7 |  |
| LIBC2 | `strncat` | `0x80049F60` | 1 |  |  |  |  | 1 |  |  |  |
| LIBC2 | `strncmp` | `0x80049FE0` | 11 |  |  | 2 |  | 5 | 2 | 2 |  |
| LIBC2 | `strncpy` | `0x8004A060` | 4 |  |  | 2 |  | 2 |  |  |  |
| LIBC2 | `printf` | `0x8004A140` | 93 | 15 | 1 | 16 |  | 33 | 14 | 14 |  |
| LIBC2 | `sprintf` | `0x8004AAD0` | 1 | 1 |  |  |  |  |  |  |  |
| LIBCD | `StSetRing` | `0x8002CA10` | 1 |  |  | 1 |  |  |  |  |  |
| LIBCD | `CdSync` | `0x8002CB84` | 1 | 1 |  |  |  |  |  |  |  |
| LIBCD | `CdControl` | `0x8002CBEC` | 5 | 3 |  | 2 |  |  |  |  |  |
| LIBCD | `CdControlB` | `0x8002CE5C` | 4 | 3 |  | 1 |  |  |  |  |  |
| LIBCD | `CdIntToPos` | `0x8002D04C` | 2 | 2 |  |  |  |  |  |  |  |
| LIBCD | `CdPosToInt` | `0x8002D150` | 2 | 2 |  |  |  |  |  |  |  |
| LIBCD | `CdSearchFile` | `0x8002E930` | 1 | 1 |  |  |  |  |  |  |  |
| LIBCD | `CdRead` | `0x8002F860` | 3 | 3 |  |  |  |  |  |  |  |
| LIBCD | `CdReadSync` | `0x8002F960` | 4 | 4 |  |  |  |  |  |  |  |
| LIBCD | `CdRead2` | `0x8002FBA0` | 1 |  |  | 1 |  |  |  |  |  |
| LIBCD | `StUnSetRing` | `0x8002FCB0` | 1 |  |  | 1 |  |  |  |  |  |
| LIBCD | `StSetStream` | `0x8002FE20` | 1 |  |  | 1 |  |  |  |  |  |
| LIBCD | `StFreeRing` | `0x8002FEB0` | 1 |  |  | 1 |  |  |  |  |  |
| LIBCD | `StGetNext` | `0x8002FFA0` | 1 |  |  | 1 |  |  |  |  |  |
| LIBCD | `StCdInterrupt` | `0x80030080` | 1 |  |  | 1 |  |  |  |  |  |
| LIBDS | `DsInit` | `0x800311F0` | 1 | 1 |  |  |  |  |  |  |  |
| LIBDS | `DsCommand` | `0x80031460` | 4 | 4 |  |  |  |  |  |  |  |
| LIBDS | `DsPacket` | `0x800316A4` | 2 | 2 |  |  |  |  |  |  |  |
| LIBDS | `DsFlush` | `0x80031C78` | 2 | 2 |  |  |  |  |  |  |  |
| LIBDS | `DsSystemStatus` | `0x80031D08` | 1 | 1 |  |  |  |  |  |  |  |
| LIBDS | `DsMix` | `0x800330D0` | 6 | 6 |  |  |  |  |  |  |  |
| LIBDS | `DsIntToPos` | `0x80033150` | 1 | 1 |  |  |  |  |  |  |  |
| LIBDS | `DsPosToInt` | `0x80033254` | 2 | 2 |  |  |  |  |  |  |  |
| LIBDS | `DsSetDebug` | `0x800332D4` | 1 | 1 |  |  |  |  |  |  |  |
| LIBDS | `DsControl` | `0x80033368` | 2 | 2 |  |  |  |  |  |  |  |
| LIBDS | `DsControlB` | `0x800333D0` | 1 | 1 |  |  |  |  |  |  |  |
| LIBDS | `DsGetToc` | `0x80033440` | 1 | 1 |  |  |  |  |  |  |  |
| LIBETC | `VSync` | `0x8002BD50` | 6 | 3 |  | 3 |  |  |  |  |  |
| LIBETC | `ResetCallback` | `0x8002BF60` | 2 | 1 |  | 1 |  |  |  |  |  |
| LIBETC | `DMACallback` | `0x8002BFC0` | 2 |  |  | 2 |  |  |  |  |  |
| LIBGPU | `SetDefDispEnv` | `0x80045E34` | 2 |  |  | 2 |  |  |  |  |  |
| LIBGPU | `SetDumpFnt` | `0x80045E70` | 7 |  | 1 | 2 |  | 1 | 1 | 1 | 1 |
| LIBGPU | `FntLoad` | `0x80045EB0` | 7 |  | 1 | 2 |  | 1 | 1 | 1 | 1 |
| LIBGPU | `FntOpen` | `0x80045F50` | 7 |  | 1 | 2 |  | 1 | 1 | 1 | 1 |
| LIBGPU | `FntFlush` | `0x80046208` | 1 | 1 |  |  |  |  |  |  |  |
| LIBGPU | `FntPrint` | `0x80046524` | 5 |  |  | 5 |  |  |  |  |  |
| LIBGPU | `ResetGraph` | `0x800468F0` | 3 |  |  |  |  | 3 |  |  |  |
| LIBGPU | `SetDispMask` | `0x80046BD4` | 3 | 1 |  | 2 |  |  |  |  |  |
| LIBGPU | `DrawSync` | `0x80046C6C` | 42 | 13 | 1 | 12 | 1 | 13 | 1 | 1 |  |
| LIBGPU | `ClearImage` | `0x80046DF0` | 2 |  |  | 2 |  |  |  |  |  |
| LIBGPU | `LoadImage` | `0x80046F18` | 21 | 20 |  | 1 |  |  |  |  |  |
| LIBGPU | `StoreImage` | `0x80046F78` | 1 | 1 |  |  |  |  |  |  |  |
| LIBGPU | `MoveImage` | `0x80046FD8` | 1 |  |  |  |  |  |  |  | 1 |
| LIBGPU | `PutDispEnv` | `0x8004749C` | 3 | 1 |  | 2 |  |  |  |  |  |
| LIBGPU | `SetDrawArea` | `0x80047A30` | 3 | 1 |  |  |  |  |  |  | 2 |
| LIBGPU | `GetTPage` | `0x80049900` | 15 | 5 |  |  |  | 1 |  |  | 9 |
| LIBGPU | `GetClut` | `0x80049940` | 15 |  |  |  |  | 7 |  |  | 8 |
| LIBGPU | `AddPrim` | `0x80049960` | 7 |  |  | 3 |  | 2 |  |  | 2 |
| LIBGPU | `SetSemiTrans` | `0x800499C0` | 17 | 1 |  |  |  | 10 |  |  | 6 |
| LIBGPU | `SetShadeTex` | `0x800499F0` | 10 | 1 |  |  |  | 9 |  |  |  |
| LIBGPU | `SetPolyFT4` | `0x80049A20` | 9 |  |  |  |  | 5 |  |  | 4 |
| LIBGPU | `SetPolyG4` | `0x80049A40` | 6 | 1 |  |  |  | 5 |  |  |  |
| LIBGPU | `SetPolyGT4` | `0x80049A60` | 2 |  |  |  |  |  |  |  | 2 |
| LIBGS | `GsSortLine` | `0x800351E0` | 2 |  | 2 |  |  |  |  |  |  |
| LIBGS | `GsSortBoxFill` | `0x80035360` | 64 | 4 | 2 | 6 |  | 45 | 2 | 3 | 2 |
| LIBGS | `GsSortPoly` | `0x80035440` | 54 |  |  | 6 | 1 | 36 |  |  | 11 |
| LIBGS | `GsSortSprite` | `0x80035610` | 373 | 22 | 23 | 61 | 2 | 194 | 28 | 41 | 2 |
| LIBGS | `GsSortFastSprite` | `0x80035E30` | 174 | 35 |  | 7 |  | 96 |  |  | 36 |
| LIBGS | `GsInitGraph` | `0x80035FB0` | 1 | 1 |  |  |  |  |  |  |  |
| LIBGS | `GsInitGraph2` | `0x80036140` | 1 | 1 |  |  |  |  |  |  |  |
| LIBGS | `GsSortClear` | `0x800363C8` | 2 | 2 |  |  |  |  |  |  |  |
| LIBGS | `GsGetActiveBuff` | `0x80036500` | 1 | 1 |  |  |  |  |  |  |  |
| LIBGS | `GsSwapDispBuff` | `0x800366C0` | 1 | 1 |  |  |  |  |  |  |  |
| LIBGS | `GsSetOrign` | `0x80036770` | 2 | 2 |  |  |  |  |  |  |  |
| LIBGS | `GsInitCoordinate2` | `0x80036790` | 22 | 8 |  |  |  |  |  |  | 14 |
| LIBGS | `GsSetLsMatrix` | `0x8003682C` | 35 | 5 |  |  |  |  |  |  | 30 |
| LIBGS | `GsSetLightMatrix` | `0x80036858` | 8 | 5 |  |  |  |  |  |  | 3 |
| LIBGS | `GsDefDispBuff` | `0x80037160` | 1 | 1 |  |  |  |  |  |  |  |
| LIBGS | `GsInit3D` | `0x80037200` | 1 | 1 |  |  |  |  |  |  |  |
| LIBGS | `GsMapModelingData` | `0x80037280` | 10 | 5 |  |  |  |  |  |  | 5 |
| LIBGS | `GsSetProjection` | `0x800372F0` | 3 | 2 |  |  |  |  |  |  | 1 |
| LIBGS | `GsSetFlatLight` | `0x80037320` | 7 | 6 |  |  |  |  |  |  | 1 |
| LIBGS | `GsSetLightMode` | `0x800378C0` | 2 | 1 |  |  |  |  |  |  | 1 |
| LIBGS | `GsSetFogParam` | `0x80037940` | 1 | 1 |  |  |  |  |  |  |  |
| LIBGS | `GsSetAmbient` | `0x80037990` | 2 | 1 |  |  |  |  |  |  | 1 |
| LIBGS | `GsDrawOt` | `0x800379E0` | 3 | 2 |  | 1 |  |  |  |  |  |
| LIBGS | `GsClearOt` | `0x80037A10` | 12 | 12 |  |  |  |  |  |  |  |
| LIBGS | `GsSortOt` | `0x80037A70` | 3 | 3 |  |  |  |  |  |  |  |
| LIBGS | `GsGetTimInfo` | `0x80037CF0` | 13 | 11 |  | 1 |  | 1 |  |  |  |
| LIBGS | `GsSetWorkBase` | `0x80037EB0` | 2 | 2 |  |  |  |  |  |  |  |
| LIBGS | `GsDefDispBuff2` | `0x80037EC0` | 1 | 1 |  |  |  |  |  |  |  |
| LIBGS | `GsSetRefView2` | `0x80037F40` | 5 | 4 |  |  |  |  |  |  | 1 |
| LIBGS | `GsGetLw` | `0x800385E0` | 40 | 5 |  |  |  |  |  |  | 35 |
| LIBGS | `GsGetLs` | `0x800388A0` | 36 | 5 |  |  |  |  |  |  | 31 |
| LIBGS | `GsGetLws` | `0x80038B70` | 1 |  |  |  |  |  |  |  | 1 |
| LIBGS | `GsLinkObject4` | `0x80038E90` | 10 | 5 |  |  |  |  |  |  | 5 |
| LIBGS | `GsSortObject4` | `0x80039020` | 5 | 2 |  |  |  |  |  |  | 3 |
| LIBGTE | `rsin` | `0x800340D0` | 58 |  |  | 7 |  | 4 | 2 | 2 | 43 |
| LIBGTE | `rcos` | `0x800341A0` | 36 |  |  |  |  |  |  |  | 36 |
| LIBGTE | `SetFogNearFar` | `0x80034240` | 1 |  |  |  |  |  |  |  | 1 |
| LIBGTE | `SquareRoot0` | `0x80034350` | 1 |  |  |  |  |  |  |  | 1 |
| LIBGTE | `ApplyMatrix` | `0x800343E0` | 1 |  |  |  |  |  |  |  | 1 |
| LIBGTE | `TransMatrix` | `0x80034430` | 3 | 2 |  |  |  |  |  |  | 1 |
| LIBGTE | `ScaleMatrix` | `0x80034460` | 16 | 3 |  |  |  |  |  |  | 13 |
| LIBGTE | `SetRotMatrix` | `0x800345A0` | 5 | 1 |  |  |  |  |  |  | 4 |
| LIBGTE | `SetTransMatrix` | `0x800345D0` | 5 | 1 |  |  |  |  |  |  | 4 |
| LIBGTE | `SetFarColor` | `0x80034700` | 1 |  |  |  |  |  |  |  | 1 |
| LIBGTE | `DpqColor` | `0x80034744` | 4 |  |  |  |  |  |  |  | 4 |
| LIBGTE | `Square0` | `0x800349D8` | 1 |  |  |  |  |  |  |  | 1 |
| LIBGTE | `RotTrans` | `0x80034B10` | 7 | 1 |  |  |  |  |  |  | 6 |
| LIBGTE | `RotMatrixYXZ` | `0x80034B40` | 4 |  |  |  |  |  |  |  | 4 |
| LIBGTE | `RotMatrixZYX` | `0x80034DD0` | 22 | 8 |  |  |  |  |  |  | 14 |
| LIBGTE | `ratan2` | `0x80035060` | 4 |  |  |  |  |  |  |  | 4 |
| LIBGTE | `RotMatrix` | `0x80035BA0` | 1 | 1 |  |  |  |  |  |  |  |
| LIBMATH | `__adddf3` | `0x8001E2E0` | 9 |  |  |  |  | 9 |  |  |  |
| LIBMATH | `__addsf3` | `0x8001E710` | 8 |  |  |  |  | 8 |  |  |  |
| LIBMATH | `__divsf3` | `0x8001E980` | 10 |  |  |  |  | 10 |  |  |  |
| LIBMATH | `__extendsfdf2` | `0x8001EAD0` | 2 |  |  |  |  | 2 |  |  |  |
| LIBMATH | `__fixsfsi` | `0x8001EC30` | 58 |  |  |  |  | 58 |  |  |  |
| LIBMATH | `__fixunssfsi` | `0x8001ECF0` | 2 |  |  |  |  | 2 |  |  |  |
| LIBMATH | `__floatsidf` | `0x8001EDC0` | 15 |  |  |  |  | 15 |  |  |  |
| LIBMATH | `__floatsisf` | `0x8001EF80` | 27 |  |  |  |  | 27 |  |  |  |
| LIBMATH | `__gesf2` | `0x8001F040` | 10 |  |  |  |  | 10 |  |  |  |
| LIBMATH | `__muldf3` | `0x8001F150` | 13 |  |  |  |  | 13 |  |  |  |
| LIBMATH | `__mulsf3` | `0x8001F550` | 21 |  |  |  |  | 21 |  |  |  |
| LIBMATH | `__nesf2` | `0x8001F690` | 1 |  |  |  |  | 1 |  |  |  |
| LIBMATH | `__subsf3` | `0x8001F6C0` | 15 |  |  |  |  | 15 |  |  |  |
| LIBMATH | `__truncdfsf2` | `0x8001F740` | 7 |  |  |  |  | 7 |  |  |  |
| LIBMCRD | `MemCardInit` | `0x8004B790` | 1 | 1 |  |  |  |  |  |  |  |
| LIBMCRD | `MemCardStart` | `0x8004B7DC` | 1 | 1 |  |  |  |  |  |  |  |
| LIBMCRD | `MemCardExist` | `0x8004B86C` | 2 | 2 |  |  |  |  |  |  |  |
| LIBMCRD | `MemCardAccept` | `0x8004BAA8` | 6 | 6 |  |  |  |  |  |  |  |
| LIBMCRD | `MemCardReadFile` | `0x8004C2F8` | 1 | 1 |  |  |  |  |  |  |  |
| LIBMCRD | `MemCardWriteFile` | `0x8004C518` | 1 | 1 |  |  |  |  |  |  |  |
| LIBMCRD | `MemCardGetDirentry` | `0x8004C738` | 1 | 1 |  |  |  |  |  |  |  |
| LIBMCRD | `MemCardSync` | `0x8004C9AC` | 2 | 2 |  |  |  |  |  |  |  |
| LIBMCRD | `MemCardCreateFile` | `0x8004CAC8` | 1 | 1 |  |  |  |  |  |  |  |
| LIBMCRD | `MemCardDeleteFile` | `0x8004CCD0` | 1 | 1 |  |  |  |  |  |  |  |
| LIBMCRD | `MemCardFormat` | `0x8004CE8C` | 1 | 1 |  |  |  |  |  |  |  |
| LIBPAD | `PadStartCom` | `0x8004E400` | 1 | 1 |  |  |  |  |  |  |  |
| LIBPAD | `PadGetState` | `0x8004E48C` | 1 | 1 |  |  |  |  |  |  |  |
| LIBPAD | `PadInfoMode` | `0x8004E54C` | 1 | 1 |  |  |  |  |  |  |  |
| LIBPAD | `PadSetActAlign` | `0x8004E7C0` | 1 | 1 |  |  |  |  |  |  |  |
| LIBPAD | `PadSetAct` | `0x8004E840` | 1 | 1 |  |  |  |  |  |  |  |
| LIBPAD | `PadInitDirect` | `0x800504E0` | 1 | 1 |  |  |  |  |  |  |  |
| LIBSN | `__main` | `0x8002BC78` | 1 | 1 |  |  |  |  |  |  |  |
| LIBSND | `SsSeqClose` | `0x8001FA5C` | 1 | 1 |  |  |  |  |  |  |  |
| LIBSND | `SsSeqSetCrescendo` | `0x8001FB50` | 1 | 1 |  |  |  |  |  |  |  |
| LIBSND | `SsSeqSetDecrescendo` | `0x8001FD14` | 1 | 1 |  |  |  |  |  |  |  |
| LIBSND | `SsEnd` | `0x8001FE40` | 1 | 1 |  |  |  |  |  |  |  |
| LIBSND | `SsInit` | `0x8001FFE0` | 1 | 1 |  |  |  |  |  |  |  |
| LIBSND | `SsSeqOpen` | `0x80020FC0` | 1 | 1 |  |  |  |  |  |  |  |
| LIBSND | `SsSeqPause` | `0x800234FC` | 1 | 1 |  |  |  |  |  |  |  |
| LIBSND | `SsSeqPlay` | `0x80023550` | 1 | 1 |  |  |  |  |  |  |  |
| LIBSND | `SsQuit` | `0x800235D0` | 1 | 1 |  |  |  |  |  |  |  |
| LIBSND | `SsSeqReplay` | `0x8002370C` | 1 | 1 |  |  |  |  |  |  |  |
| LIBSND | `SsSetMVol` | `0x80023880` | 2 | 1 |  | 1 |  |  |  |  |  |
| LIBSND | `SsStart2` | `0x80023EA0` | 1 | 1 |  |  |  |  |  |  |  |
| LIBSND | `SsSetSerialVol` | `0x80024EE0` | 3 |  |  | 3 |  |  |  |  |  |
| LIBSND | `SsSetTableSize` | `0x80024FF0` | 1 | 1 |  |  |  |  |  |  |  |
| LIBSND | `SsSetTickMode` | `0x80025210` | 1 | 1 |  |  |  |  |  |  |  |
| LIBSND | `SsVoKeyOff` | `0x80025360` | 6 | 6 |  |  |  |  |  |  |  |
| LIBSND | `SsVoKeyOn` | `0x800253A0` | 5 | 5 |  |  |  |  |  |  |  |
| LIBSND | `SsSeqSetVol` | `0x80025480` | 4 | 4 |  |  |  |  |  |  |  |
| LIBSND | `SsUtAllKeyOff` | `0x80025840` | 1 | 1 |  |  |  |  |  |  |  |
| LIBSND | `SsUtSetReverbDepth` | `0x80026EC0` | 1 | 1 |  |  |  |  |  |  |  |
| LIBSND | `SsUtSetReverbType` | `0x80026F50` | 1 | 1 |  |  |  |  |  |  |  |
| LIBSND | `SsUtReverbOn` | `0x80027130` | 1 | 1 |  |  |  |  |  |  |  |
| LIBSND | `SsSetMono` | `0x8002AD60` | 1 | 1 |  |  |  |  |  |  |  |
| LIBSND | `SsSetStereo` | `0x8002AD70` | 1 | 1 |  |  |  |  |  |  |  |
| LIBSND | `SsVabClose` | `0x8002AD80` | 1 | 1 |  |  |  |  |  |  |  |
| LIBSND | `SsVabOpenHead` | `0x8002B180` | 2 | 2 |  |  |  |  |  |  |  |
| LIBSND | `SsVabTransBody` | `0x8002B940` | 2 | 2 |  |  |  |  |  |  |  |
| LIBSND | `SsVabTransCompleted` | `0x8002BAF0` | 2 | 2 |  |  |  |  |  |  |  |

### Library data that the game code reads

The game C also uses library data by address. The platform layer must supply
these too. The list has each data symbol that a library object and a game
object both use (US, from the relocations). A C file that reaches the same
data through a different symbol is not in it.

| Symbol (US) | Library objects that use it | Game files |
|---|---|---|
| `gActiveBuffer` (`0x800972FC`) | LIBGS `GS_001`, `GS_002`, `GS_003`, `GS_010`, `GS_133` to `GS_135` | 173. The index of the active draw buffer |
| `PSDBASEX`, `PSDBASEY` | LIBGS `GS_001`, `GS_002`, `GS_003`, `GS_010`, `GS_103`, `GS_127` | `src/main/80017F34.c` |
| `GsDRAWENV` | LIBGS `GS_003` | `src/main/80015388.c` |
| `GsDISPENV` | LIBGS `GS_001`, `GS_010` | `src/main/80015388.c` |
| `GsOUT_PACKET_P` | LIBGS `GS_124`, `OBJT2` and the `GsSort` objects | `src/main/80012F08.c`. The packet address that `GsSetWorkBase` sets |
| `StCdIntrFlag` | LIBCD `C_002`, `C_011` | `src/job/dm/800A8468.c` |
| `rcossin_tbl` | LIBGTE `FGO_01`, `FGO_02`, `FGO_03` | `src/job/vs/8009FCE0.c`. A table that the `RotMatrix` functions read |

## Library code in `JOB/DM.X`

The same signatures were compared with the seven overlays of each disc. Only
objects with 32 known bytes or more were used. One overlay has library code:
`JOB/DM.X` has the MDEC library, LIBPRESS. This code is matched C and
hand-written asm in the repo, with the `Mdec_` names ([`names.md`](names.md)).
The counts in this file do not include it.

| Object | US | JP | Version |
|---|---|---|---|
| LIBPRESS `LIBPRESS` | `0x800A8B1C`, `0x690` bytes | `0x800A6C7C`, `0x690` bytes | Same signature in 4.2, 4.3 and 4.4 |
| LIBPRESS `VLC` | `0x800A91AC`, `0x3A0` bytes | `0x800A730C`, `0x3A0` bytes | 4.2 on both discs. The 4.3 object is different |

| Name in the repo | US address | PsyQ name |
|---|---|---|
| `Mdec_Init` | `0x800A8B1C` | `DecDCTReset` |
| `Mdec_GetTables` | `0x800A8B50` | `DecDCTGetEnv` |
| `Mdec_SetTables` | `0x800A8BDC` | `DecDCTPutEnv` |
| `Mdec_GetCodeSize` | `0x800A8C74` | `DecDCTBufSize` |
| `Mdec_StartDecode` | `0x800A8C80` | `DecDCTin` |
| `Mdec_ReceiveImage` | `0x800A8CFC` | `DecDCTout` |
| `Mdec_SyncIn` | `0x800A8D1C` | `DecDCTinSync` |
| `Mdec_SyncOut` | `0x800A8D58` | `DecDCToutSync` |
| `Mdec_SetInCallback` | `0x800A8D94` | `DecDCTinCallback` |
| `Mdec_SetOutCallback` | `0x800A8DB8` | `DecDCToutCallback` |
| `Mdec_SetVlcSize` | `0x800A91AC` | `DecDCTvlcSize` |
| `Mdec_DecodeVlc` | `0x800A91DC` | `DecDCTvlc` |

`Mdec_Reset`, `Mdec_StartDmaIn`, `Mdec_StartDmaOut`, `Mdec_WaitIn`,
`Mdec_WaitOut`, `Mdec_GetStatus` and `Mdec_HandleTimeout` are static functions
of the object. They have no public name.

## Not done

- The library data, read-only data and BSS are not split by object.
- The `Mdec_` functions keep their names in the source.
- The static functions have no names.
