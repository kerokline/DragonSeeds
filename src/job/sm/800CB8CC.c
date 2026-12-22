#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Portrait_Load(s32 arg0);
void Tim_LoadBackground(s32 arg0);
void Tim_LoadEntryAt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void Text_Init(void);

void Dlg_ResetText(void);
void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

extern Unk24 gSprites[];
extern Unk24 D_8010DB20;
extern Unk24 D_8010DAF8;
extern Unk24 D_8010DB48;
extern s32 D_8010DAE0;
extern u8 D_8010DAA0;
extern u8 gShopMenuFrames;
extern u8 gShopSlideStep;
extern s32 gShopFrameCount;
extern u8 gShopMenuOpen;
extern u8 gShopMenuCursor;
extern s16 gBreedPhrase;
extern s16 D_80100BE8;
extern u8 D_80100BDA;
extern u8 D_80100BE5;
extern u8 gNurseryBoosts[];
extern u8 D_80100BDE;
extern s16 D_80100BDC;
extern u8 gBreedNameSum;
extern s32 gBreedSpecies;
extern u8 gChoiceCursor;
extern s32 gLabRoom;
extern s32 gReceptionStep;

/* US 0x800CB8CC */
void Lab_Init(void) {
    func_800D6FCC(&gSprites[6], 0x1000000, 0, 0, 0, 0x2C0, 0x1F0);
    func_800D6FCC(&gSprites[7], 0x1000000, 0x17, 0, 0, 0x2C0, 0x1F2);
    gSprites[7].unk8 = 0xB0;
    gSprites[7].unkA = 0xE0;
    gSprites[7].unk4 = 0xC4;
    gSprites[7].unk6 = -0x68;
    func_800D6FCC(&gSprites[8], 0x1000000, 0x19, 0, 0, 0x2C0, 0x1F2);
    gSprites[8].unk8 = 0x80;
    gSprites[8].unkA = 0x20;
    gSprites[8].unk4 = 0xC4;
    gSprites[8].unk6 = -0x30;
    func_800D6FCC(&gSprites[9], 0x1000000, 0x19, 0, 0x20, 0x2C0, 0x1F2);
    gSprites[9].unk8 = 0x80;
    gSprites[9].unkA = 0x20;
    gSprites[9].unk4 = 0xC4;
    gSprites[9].unk6 = -0x10;
    Sprite_Set(2, 0, 0x300, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E4);
    Sprite_Set(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
    gSprites[2].unk1A = 8;
    gSprites[3].unk1A = 0xC;
    gSprites[3].unk1E = 0;
    gSprites[2].unk1E = 0;
    func_800D6FCC(&D_8010DB20, 0, 0x1C, 0, 0, 0x380, 0x1E4);
    D_8010DB20.unk8 = 0x10;
    D_8010DB20.unkA = 0x10;
    D_8010DB20.unk4 = -8;
    D_8010DB20.unk6 = 0x58;
    func_800D6FCC(&D_8010DAF8, 0, 0x19, 0, 0x70, 0x3A0, 0x1E1);
    D_8010DAF8.unk4 = -0x154;
    D_8010DAF8.unk6 = -0x58;
    D_8010DAF8.unk8 = 0x80;
    D_8010DAF8.unkA = 0x58;
    func_800D6FCC(&D_8010DB48, 0, 0x1B, 0, 0, 0x380, 0x1E9);
    D_8010DAE0 = 0x40000000;
    Tim_LoadBackground(0x10);
    Portrait_Load(0);
    gSprites[7].unk4 = 0xC4;
    gSprites[8].unk4 = 0xC4;
    gSprites[8].unk6 = -0x30;
    gSprites[9].unkA = 0x20;
    gSprites[9].unk4 = 0xC4;
    gSprites[9].unk6 = -0x10;
    Tim_LoadEntryAt(0x14, 0x260, 0x60, 0x2C0, 0x1F8);
    Tim_LoadEntryAt(0x15, 0x2C0, 0, 0x2C0, 0x1F9);
    Tim_LoadEntryAt(0x1F, 0x240, 0x170, 0x3A0, 0x1E1);
    Tim_LoadEntryAt(0x20, 0x240, 0x1C8, 0x3A0, 0x1E2);
    Text_Init();
    D_8010DAA0 = 0;
    gShopMenuFrames = 0;
    gShopSlideStep = 0;
    gShopFrameCount = 0;
    gShopMenuOpen = 1;
    gShopMenuCursor = 0;
    gBreedPhrase = 0;
    D_80100BE8 = 0;
    Dlg_ResetText();
    D_80100BDA = 0;
    D_80100BE5 = 0;
    gNurseryBoosts[1] = 0;
    gNurseryBoosts[0] = 0;
    D_80100BDE = 0;
    D_80100BDC = 0x240;
    gBreedNameSum = 0;
    gBreedSpecies = 0;
    gChoiceCursor = 0;
    gLabRoom = 0x80000001;
    gReceptionStep = 0x80000000;
    Fade_Start(0x10000, 0x20, 0x50000000, 0);
}
