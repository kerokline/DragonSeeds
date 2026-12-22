#include "common.h"
#include "exe.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} S2708;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} S0AF4;

extern S2708 gDmVars;
extern s16 D_800B0A14[];
extern S0AF4 D_800B0AF4[];
void Text_SetGlyphStyle(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Text_DrawGlyph(s16, s16, s32, s32);
void Text_DrawNumber(s32, s32, s32, s32);
void Sprite_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Num_SplitDigits(s32 *, s32 *);
void GsSortSprite(GsSPRITE *, GsOT *, s32);

/* US 0x800A32A4 (JOB/DM.X) */
#ifdef VERSION_JP
/* JP 0x800A15E4: the same panel with the JP text layout. */
void LoadGame_DrawSaveInfo(s32 arg0) {
    s32 buf[8];
    s32 n;

    for (n = 0; n < 4; n++) {
        Text_DrawGlyph(D_800B0A14[n], n * 32 + 0xA0, 0x80, 3);
    }
    Sprite_Set(0, 0, 0x312, 0x100, 0, 0, 0, 8, 0x10, 0, 0, 0x380, 0x1E4);
    n = D_800922F0[arg0][gDmVars.unk0 + gDmVars.unk4].unk28;
    Num_SplitDigits(&n, buf);
    for (n = 0; n < 4; n++) {
        gSprites[0].y = 8;
        gSprites[0].x = n * 8 - 0x20;
        gSprites[0].u = D_800B0AF4[buf[n + 4]].unk0;
        gSprites[0].v = D_800B0AF4[buf[n + 4]].unk2;
        GsSortSprite(&gSprites[0], &gOt0[D_800972FC], 3);
    }
    Text_DrawNumber(n = D_800922F0[arg0][gDmVars.unk0 + gDmVars.unk4].unk2C, 0xB0, 0x80, 2);
    Text_DrawNumber(n = D_800922F0[arg0][gDmVars.unk0 + gDmVars.unk4].unk30, 0xD0, 0x80, 2);
    Text_DrawNumber(n = D_800922F0[arg0][gDmVars.unk0 + gDmVars.unk4].unk34, 0xF0, 0x80, 2);
    for (n = 0; n < 6; n++) {
        Text_DrawGlyph(D_800922F0[arg0][gDmVars.unk0 + gDmVars.unk4].unk0[n], n * 16 + 0x80, 0x90, 3);
    }
}
#else
void LoadGame_DrawSaveInfo(s32 arg0) {
    s32 buf[8];
    s32 n;
    s32 i;

    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    n = D_800922F0[arg0][gDmVars.unk0 + gDmVars.unk4].unk2C - 1;
    for (i = 0; i < 9; i++) {
        Text_DrawGlyph(D_800B0A14[n * 9 + i], i * 8 + 0x80, 0x81, 3);
    }
    Text_DrawNumber(n = D_800922F0[arg0][gDmVars.unk0 + gDmVars.unk4].unk30, 0xC8, 0x80, 2);
    Text_DrawGlyph(0x5AF, 0xD8, 0x7F, 3);
    Sprite_Set(0, 0, 0x312, 0x100, 0, 0, 0, 8, 0x10, 0, 0, 0x380, 0x1E4);
    n = D_800922F0[arg0][gDmVars.unk0 + gDmVars.unk4].unk28;
    Num_SplitDigits(&n, buf);
    for (n = 0; n < 4; n++) {
        gSprites[0].y = 8;
        gSprites[0].x = n * 8 + 0x48;
        gSprites[0].u = D_800B0AF4[buf[n + 4]].unk0;
        gSprites[0].v = D_800B0AF4[buf[n + 4]].unk2;
        GsSortSprite(&gSprites[0], &gOt0[D_800972FC], 3);
    }
    for (n = 0; n < 10; n++) {
        Text_DrawGlyph(D_800922F0[arg0][gDmVars.unk0 + gDmVars.unk4].unk0[n], n * 8 + 0x80, 0x90, 3);
    }
}
#endif
