# The Biobank: dragon storage

Status: **measured** 2026-12-20 on the US disc, from the disassembly of
`Biobank_Cells` (`JOB/SM.X`, US `0x800CFCA4`-`0x800D116B`,
`asm/us/job/sm/sm_text_3258C.s`) and the matched C of `Lab_Biobank`
(`src/job/sm/800CF554.c`) and `Biobank_Menu` (`src/job/sm/800CF904.c`).
Lines marked **inferred** or **guess** are not measured. All addresses are
US. The text lines were decoded with the US code map ([`text.md`](text.md))
and are described, not quoted.

## Summary

- The Biobank is a room of the Clone Lab. Its step table is
  `gBiobankSteps` (`0x80100CB8`, 4 steps). `Biobank_Cells` is step 2. The
  menu (`Biobank_Menu`) starts it with choice 0.
- The Biobank has 16 cells. Cell `n` (0 to 15) is record slot `n + 1` of
  the save block. Slot 0 is the current dragon. Slot 17 is the Nursery
  record ([`breeding.md`](breeding.md)).
- The player can store the current dragon in an empty cell, take a dragon
  out of a cell, or exchange the current dragon with a stored one.
- A cocooned dragon cannot be stored.
- A dragon taken out of a cell leaves its data in the cell. When that
  dragon is lost, the cell can make it again, with a chance of 1 in 2.

## The screen

Status: **measured** from the draw loops at `0x800CFF7C`-`0x800D0344`.

- Two columns of 8 cells. The label of cell `n` is the glyph `0x5C0 + n`,
  the letters A to P ([`text.md`](text.md), code map).
- A full cell shows the name of its dragon: the 10 codes at record offset
  `0x04`. A cell is full when record offset `0x00` is not 0.
- The cursor `gBiobankCursor` (`0x8010D3D4`, 0 to 15) is the cell. Up and
  down (`0x1000`, `0x4000`) move in a column and wrap. Either of `0x2000`
  and `0x8000` changes the column (cursor plus or minus 8).
- A help list of 3 short labels (`0x8010ADB8`, 3 rows of 10 codes) names the
  buttons.
- Button `0x20` on a full cell calls `Dragon_CalcDamageEvasion(0, cell + 1)`
  and sets `gDlgLineDone` to 2. The data view then draws
  `Dragon_DrawSummary` (`0x800A18AC`), `Dragon_DrawStatusPanel`
  (`0x800A1E58`) and `Dragon_DrawGearPanel` (`0x800A24F4`) for that slot.
  **inferred**: the status panels of the stored dragon. The same button
  closes the view.
- Cancel (`0x10`) goes back to `Biobank_Menu` (`gBiobankStep` =
  `0x80000001`) and puts the cursor on cell 0.

## The actions

The action byte is `gBiobankAction` (`0x8010D3D5`). Confirm (`0x40`) on a
cell sets it from the state of slot 0 and of the cell
(`0x800D0484`-`0x800D0628`):

| Slot 0 | Slot 0 offset `0x03` | Cell | Action | Line (subject) |
|---|---|---|---|---|
| empty | | full | 1: take out | `0x8010A9AC`: revive this dragon? |
| empty | | empty, and `gBiobankLastCell` is `cell + 1` | 4: remake | `0x8010AADC`: the cell keeps some memory |
| empty | | empty, other cases | none | `0x8010AA44`: the cell keeps no memory |
| full | 0 | any | none | `0x8010AD20`: a cocooned dragon cannot be saved |
| full | 1 | empty | 2: store | `0x8010A8A0`: save your dragon? |
| full | 1 | full | 3: exchange | `0x8010A794`: exchange with your dragon? |
| full | other | any | none | no line |

Actions 1 to 3 then show a yes/no choice (`Menu_DrawChoices`, 2 items,
cursor `gChoiceCursor` (`0x80100BD8`)). Yes does the action
(`0x800D08D4`-`0x800D0DE0`):

| Action | What the code does |
|---|---|
| 1: take out | `gBiobankLastCell` = `cell + 1` when the cell offset `0x00` is 1, and 0 when it is not. Copy the `0x82` bytes of the cell to slot 0. Then set the cell offset `0x00` to 0, `0x6F` to 100 and `0x75` to 78. The other bytes of the cell stay |
| 2: store | Copy slot 0 to the cell. Clear slot 0 with `Mem_Clear(slot 0, 0x82)`. Then set slot 0 offset `0x6F` to 100 and `0x75` to 78. Clear `gBiobankLastCell` |
| 3: exchange | Copy slot 0 to a stack buffer, the cell to slot 0, and the buffer to the cell. Clear `gBiobankLastCell` |

The copies are 8 blocks of 16 bytes and one halfword, `0x82` bytes in all.
No field changes on a copy. The age, the stage and the values stay as they
were. **inferred**: time does not pass for a stored dragon, because
`Dragon_ApplyGrowth` works on slot `arg2` (always 0) and slot 17 only
([`breeding.md`](breeding.md), "What Dragon_ApplyGrowth does").

**inferred**: 100 and 78 mean "no weapon" and "no reflector". See
[`forest.md`](forest.md), "The record of a wild dragon".

## The remake (action 4)

Status: **measured** from `0x800D0E60`-`0x800D0FF0`. The line text is
described, not quoted.

`gBiobankLastCell` (exe `.data`, one byte) holds the cell of the last dragon that
action 1 took out, plus 1. Action 1 sets it only for a record with marker 1,
so a wild dragon (marker 2) never sets it. JP has no such test: each take-out
sets it ([`regions.md`](regions.md)). These clear it:

- Biobank actions 2 and 3, and the end of a remake.
- The forest release ([`forest.md`](forest.md), state 18).
- `Dragon_ApplyGrowth`, at the three places where it clears a record
  (`0x800BE6D4`, `0x800BE8E4`, `0x800BE9B0`).
- `Nursery_MakeDragon` (`0x800D2014`).

So the remake is possible only when slot 0 is empty for another reason.
**measured** (native program, US and JP, 2026-12-24): a dragon that dies in a
tournament match leaves slot 0 empty, and `gBiobankLastCell` keeps its value.
The next visit offers the remake. The objects agree with PCSX-Redux
(`native/tests/biobank-us.txt` and `biobank-jp.txt`).

The remake:

1. Confirm sets `gRemakePhase` (`0x8010D3D6`) to 1. For 65 frames the step calls
   `Biobank_DrawRemake` (`0x800D6158`). It draws an effect
   of four strands of balls and lines of random glyphs.
2. Then `gRemakeResult` (`0x8010D3D8`) = `Rng_Range(2)`.
3. On 0, the step sets the cell offset `0x00` back to 1. The old data is
   still in the cell (action 1 does not clear it), so the dragon is in its
   cell again, as it was when it was taken out, but with no gear. The
   result line (`gRemakeResultTexts[0]`) says that the resynthesis worked.
4. On 1, nothing changes. The result line (`gRemakeResultTexts[1]`) says that the
   data is damaged and the resynthesis failed.
5. Both results end with `gBiobankLastCell` = 0. So there is one try.

## What this means for a player

- There are 16 cells, A to P.
- The current dragon cannot go into a cell while it is in a cocoon.
- A stored dragon does not age or grow. **inferred**, see above.
- When the current dragon is lost after the player took it out of a cell,
  that cell can make it again. The chance is 1 in 2, and there is one try.
  The dragon comes back with the age and values that it had when it left
  the cell, and with no gear. A released dragon, a dragon that left from
  old age, and a wild dragon cannot be made again.

## Not done

- The code that empties slot 0 after a lost battle. The run above shows only the
  result, and only for the tournament. The Wager Place is not tried.
- `Biobank_DrawRemake`, `Shop_SlideDistance` (`0x800D7080`) and
  `Dragon_CalcDamageEvasion` (`0x800BF310`).
- The help counter `gBiobankHelpPage` and `gBiobankHelpFrames` (the step counts frames to
  57 while the first line shows).
- JP is not read.

## For a matching try

| Item | Value |
|---|---|
| Size | `0x14C8` bytes, 1330 instructions (`nonmatching Biobank_Cells, 0x14C8`) |
| Frame | `0x108` bytes. Saves `$ra`, `$fp`, `$s7`-`$s0` at `0x104` down to `0xE0`. A sprite struct on the stack at `0xB0` (passed to `Sprite_Init` (`0x800D6FCC`) and `GsSortSprite` (`0x80035610`)), a `0x82`-byte record buffer at `0x28` for the exchange |
| Jump tables | None. The step is an `if` chain on the pad bits and `gBiobankAction` |
| Start | `gBiobankStep < 0` and `D_8008A756 == 0`: clear bit 31, set `gDlgText` = `gBiobankHelpText`, clear `gDlgLineDone` and the step bytes, as in the matched `Biobank_Menu` |

Callees: `Sprite_Init` (3), `Fade_Start` (3), `Biobank_DrawRemake` (2),
`GsSortSprite` (2), `Text_DrawGlyphOt2` (2), `Dlg_DrawNextIcon` (2),
`Shop_SlideDistance`, `Dragon_CalcDamageEvasion`, `Dragon_DrawGearPanel`,
`Dragon_DrawStatusPanel`, `Dragon_DrawSummary`, `GsSortPoly` (`0x80035440`),
`Mem_Clear`, `Text_SetGlyphStyle`, `Text_DrawGlyph`, `Rng_Range`,
`Menu_DrawChoices`, `Snd_PlaySe` (15).

Globals, with proposed C types:

| Global | Type | Use |
|---|---|---|
| `gBiobankCursor` | `u8` | cell cursor, 0 to 15 |
| `gBiobankAction` | `u8` | action, 0 to 4 |
| `gRemakePhase`, `gRemakeFrames` (`0x8010D3D7`) | `u8`, `u8` | remake phase, remake frame count |
| `gRemakeResult` | `u8` | remake result |
| `gBiobankCellsReady` | `u8` | first-frame flag |
| `gBiobankHelpPage`, `gBiobankHelpFrames` | `u8`, `u8` | help counters |
| `gChoiceCursor` | `u8` | yes/no cursor |
| `gShopDlgWindow` (`0x8010DAB8`) | `Unk24`-like sprite | cell frames |
| `gDlgEmptyLine` (`0x8009FAB8`) | `u16[]` | an empty line: the grid shows when `gDlgText` points here |
| `gRemakeResultTexts` | `u16 *[2]` | the two remake results |
| `gBiobankButtonLabels` | `s16[3][10]` | the help labels |
| `gSave` | save block | records at `0x320 + slot * 0x82` |
| `gBiobankLastCell` | `u8` | last cell taken out, plus 1 |

Siblings to start from: `Biobank_Menu` (`src/job/sm/800CF904.c`) and
`Biobank_Greet` (`src/job/sm/800CF620.c`) for the start block and the pad
idiom. No matched function calls the three status panels yet; their own
matched C (`src/job/sm/800A18AC.c`, `800A1E58.c`, `800A24F4.c`) gives the
prototypes. The record copies are struct assignments of a `0x82`-byte struct:
the compiler emits the `lwl`/`lwr` loop when the address is not aligned.

Odd things:

- Action 1 writes 100 and 78 to the gear bytes of the cell after it marks
  the cell empty. Action 2 writes them to slot 0 after it clears slot 0.
  So an empty record can hold non-zero gear bytes.
- The confirm code tests slot 0 first and the cell second. Keep that order
  in the C.
