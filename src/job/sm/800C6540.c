#include "sm.h"

/* The field names are the US offsets. On JP, unk238 is at 0x228 and unk348
 * is at 0x328. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x228];
    /* 0x228 */ u8 unk238;
    /* 0x229 */ u8 unk239[0xFF];
    /* 0x328 */ s32 unk348;
#else
    /* 0x000 */ u8 unk0[0x238];
    /* 0x238 */ u8 unk238;
    /* 0x239 */ u8 unk239[0x10F];
    /* 0x348 */ s32 unk348;
#endif
} Unk84350;

/* Functions in the US exe that are not named yet. */
s32 Rng_Range(s32 arg0);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Portrait_Load(s32 arg0);
void Tim_LoadBackground(s32 arg0);
void Tim_LoadEntryAt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void Text_Init(void);
void func_80035610(void *arg0, void *arg1, s32 arg2);

void Dlg_ResetText(void);
void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

extern Unk24 gSprites[];
extern Unk24 D_8010DB20;
extern Unk24 D_8010D328;
extern Unk24 D_8010DB48;
extern s32 D_8010DAE0;
extern s16 D_800972FC;
extern u8 gOt2[][20];
extern u8 gShopMenuFrames;
extern u8 D_8010D322;
extern u8 gShopSlideStep;
extern s32 gShopFrameCount;
extern u8 gShopMenuOpen;
extern u8 gShopMenuCursor;
extern u8 D_800FCEA4;
extern Unk84350 gSave;
extern u8 D_80084588;
extern s16 D_8010D380;
extern s32 gJunkDayItems[];
extern u8 gShopGearKind;
extern u8 D_8010D323;
extern u8 D_8010D34C;
extern u8 gChoiceCursor;
extern s32 gJunkShopStep;

/* US 0x800C6540 */
void JunkShop_Init(void) {
    s16 i;
    s32 n;

    func_800D6FCC(&gSprites[7], 0x1000000, 0x17, 0, 0, 0x2C0, 0x1F2);
    gSprites[7].unk8 = 0xB0;
    gSprites[7].unkA = 0xE0;
    gSprites[7].unk4 = 0x100;
    gSprites[7].unk6 = -0x68;
    func_800D6FCC(&gSprites[8], 0x1000000, 0x19, 0, 0, 0x2C0, 0x1F2);
    gSprites[8].unk8 = 0x80;
    gSprites[8].unkA = 0x20;
    gSprites[8].unk4 = 0x100;
    gSprites[8].unk6 = -0x30;
    func_800D6FCC(&gSprites[9], 0x1000000, 0x19, 0, 0x20, 0x2C0, 0x1F2);
    gSprites[9].unk8 = 0x80;
    gSprites[9].unkA = 0x20;
    gSprites[9].unk4 = 0x100;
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
    func_800D6FCC(&D_8010D328, 0x1000000, 0xA, 0, 0, 0x2C0, 0x1F9);
    D_8010D328.unk8 = 0x68;
    D_8010D328.unkA = 0x68;
    D_8010D328.unk6 = -0x4C;
    func_800D6FCC(&D_8010DB48, 0, 0x1B, 0, 0x70, 0x380, 0x1E9);
    D_8010DB48.unk8 = 0x40;
    D_8010DB48.unkA = 0x18;
    D_8010DB48.unk4 = 0x30;
    for (i = 0; i < 2; i++) {
        D_8010DB48.unk6 = i * 24 + 0x38;
        func_80035610(&D_8010DB48, gOt2[D_800972FC], 1);
    }
    D_8010DAE0 = 0x40000000;
    Tim_LoadBackground(4);
    Portrait_Load(0);
    gSprites[7].unk4 = 0x100;
    gSprites[8].unk4 = 0x100;
    gSprites[8].unk6 = -0x30;
    gSprites[9].unkA = 0x20;
    gSprites[9].unk4 = 0x100;
    gSprites[9].unk6 = -0x10;
    Text_Init();
    gShopMenuFrames = 0;
    D_8010D322 = 0;
    gShopSlideStep = 0;
    gShopFrameCount = 0;
    gShopMenuOpen = 1;
    gShopMenuCursor = 0;
    D_800FCEA4 = 3;
    if (!((gSave.unk238 & 2) && (gSave.unk348 & 0xFFFF0000) == 0x10000) &&
        gSave.unk238 >= 2) {
        gSave.unk238 = 0;
    }
    if (D_80084588 == 0) {
        D_8010D380 = 0;
        gJunkDayItems[0] = Rng_Range(10);
        gJunkDayItems[1] = Rng_Range(10);
        while (gJunkDayItems[0] == gJunkDayItems[1]) {
            gJunkDayItems[1] = Rng_Range(10);
        }
        Tim_LoadEntryAt(gJunkDayItems[0] + 6, 0x280, 0, 0x2C0, 0x1F9);
        Tim_LoadEntryAt(gJunkDayItems[1] + 6, 0x280, 0x68, 0x2C0, 0x1FA);
    } else {
        gShopGearKind = Rng_Range(2);
        n = Rng_Range(9);
        D_8010D323 = (n + 0x29 - gShopGearKind * 11) * 2;
        Tim_LoadEntryAt((s16)n + (0x60 - gShopGearKind * 50), 0x280, 0, 0x2C0, 0x1F9);
        D_8010D34C = 2;
    }
    Dlg_ResetText();
    gChoiceCursor = 0;
    if ((gSave.unk238 & 2) && (gSave.unk348 & 0xFFFF0000) == 0x10000) {
        gJunkShopStep = 0x8000000B;
    } else {
        gJunkShopStep = 0x80000001;
    }
    Fade_Start(0x10000, 0x20, 0x50000000, 0);
}
