#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB,
                   s32 argC);

extern UnkAE40 gMiniGame;
extern s16 gTileCells[8];
extern s32 gSpecialGameState;

/* US 0x800D9268 */
void SpecialGame_Reset(void) {
    gMiniGame.unk0 = 0;
    gMiniGame.unkE = 5;
    gMiniGame.unk2 = 0;
    gMiniGame.unk4 = 0;
    gMiniGame.unk6 = 0;
    gMiniGame.unk8 = 0;
    gMiniGame.unkC = 0;
    gMiniGame.unk10 = 0;
    gMiniGame.unk12 = 0;
    gMiniGame.unk14 = 0;
    gMiniGame.unk16 = -8;
    gMiniGame.unk18 = 0;
    gMiniGame.unk1A = 0;
    gMiniGame.unk1C = 0;
    gMiniGame.unk20 = 0;
    gTileCells[0] = 0;
    gTileCells[1] = 0;
    gTileCells[2] = 0;
    gTileCells[3] = 0;
    gTileCells[4] = 0;
    gTileCells[6] = 0;
    gTileCells[7] = 0;
    gSpecialGameState = 0;
    func_8001AE4C(0, 0, 0x300, 0x100, 0, 0xC0, 0xD0, 0x10, 0x10, 0, 0, 0x380,
                  0x1E4);
}
