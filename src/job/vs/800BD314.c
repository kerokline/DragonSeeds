#include "common.h"

/* A PsyQ GsSPRITE (libgs.h layout). */
typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b;
    u8 pad;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} GsSPRITE;

typedef struct {
    s16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 unk8;
    u8 pad9;
    u8 unkA;
    u8 padB;
} Struct_8009E404;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_800EDBE0;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_800EC0C8;

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_800EDBA8;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    s32 unk38;
    s32 unk3C;
} Struct_800EE5B8;

typedef struct {
    u8 unk0[0x14];
} Struct_8005AC58;

typedef struct {
    s16 x, y, w, h;
} RECT;

void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlayXa(s32 arg0);
void Snd_StopXa(void);
void Tex_SetSprite(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void GsSortFastSprite(GsSPRITE *arg0, Struct_8005AC58 *arg1, s32 arg2);
void MoveImage(RECT *arg0, s32 arg1, s32 arg2);
void Fighter_SetAnim(s32 arg0, s32 arg1);

extern Struct_8005AC58 gOt0[];
extern s16 gBattleSetup[];
extern s16 D_80084344;
extern s16 D_8008A756;
extern s32 gPadPressed;
extern s32 gPadHeld;

/* The buttons that skip the screen. */
#ifdef VERSION_JP
#define BD314_SKIP_PAD (gPadHeld & 0x800)
#else
#define BD314_SKIP_PAD (gPadPressed & 0x840)
#endif

/*
 * JP draws sprite 9 only. Its D_8009E404 table has two rows less
 * before these sprites, and sprite 9 starts at another x.
 */
#ifdef VERSION_JP
#define BD314_ROW 3
#define BD314_X9 -0x44
#else
#define BD314_ROW 5
#define BD314_X9 -8
#endif
typedef struct {
    s32 unk0[6];
    s32 unk18[2];
    s32 unk20[2];
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
} Struct_8008A998;

extern Struct_8008A998 gBattleCtx;
extern s32 D_8008D610[];
extern s32 D_8008D664;
extern GsSPRITE gSprites[];
extern s16 D_800972FC;
extern const Struct_8009E404 D_8009E404[];
extern s32 D_800C8E5C;
extern s32 D_800C8E60;
extern u8 D_800C8F14[][11];
extern Struct_800EC0C8 gFxAction[];
extern s32 gFlashMode;
extern s32 gCamOrbitMotion;
typedef struct {
    s32 unk0[2];
    s32 unk8[2];
} Struct_800EDB68;

extern s32 gCommands[][2];
extern s32 gBattleRound;
extern s16 gFxSeq[];
extern Struct_800EDBA8 gVibration[];
extern s32 gFighterAnim[];
extern s32 D_800EDBC0;
extern s32 D_800EDBD4;
extern Struct_800EDBE0 gCamOrbit;
extern s32 gBattleFlags;
extern Struct_800EE5B8 D_800EE5B8[];
extern s32 gFighterStatus[];
extern s32 D_800EEE1C;
extern s32 gCamMode;
extern s32 gSeRequest;
extern s32 D_800EF894;

/* US 0x800BD314 */
void Battle_EndOnePlayer(void) {
    RECT rect;
    s32 i;
    s32 n;
    s32 hi;
    s32 mode;
    s32 flags;

    hi = 0x80000000;
    if (D_8008D610[21] & 0x80000000) {
        D_8008D610[21] &= 0x7FFFFFFF;
        D_8008D610[20] = 0;
        D_8008D610[24] = 0x14A;
        if (gBattleFlags & 0x4000) {
            if (D_800EEE1C > 0) {
                D_8008D610[21] = hi;
#ifndef VERSION_JP
                gSprites[8].attribute = hi;
#endif
                gSprites[9].attribute = hi;
            } else {
                Fighter_SetAnim(1, 8);
                gCamMode = D_800C8F14[D_800EE5B8[1].unk38][D_800EE5B8[1].unk3C] + 1;
                gCamOrbit.unk0 = 0xC0;
                gCamOrbit.unk2 = 0x780;
                Tex_SetSprite(3, &gSprites[9], 0, 0);
#ifndef VERSION_JP
                gSprites[8].attribute = hi;
#endif
                gSprites[9].attribute = hi;
                gBattleCtx.unk18[1] = 1;
                D_800EF894 = D_800C8E60;
                if (gCommands[0][gBattleRound] != 5) {
                    for (n = 3; n >= 0; n--) {
                        gFxAction[n].unk2 = 0;
                    }
                }
            }
        } else {
#ifndef VERSION_JP
            Tex_SetSprite(3, &gSprites[8], 0, 0);
#endif
            Tex_SetSprite(3, &gSprites[9], 0, 0);
            n = BD314_ROW;
            mode = 0x20001;
            gSprites[9].x = BD314_X9;
            if (gFighterStatus[0] > 0) {
                gCamMode = 8;
                D_8008D610[24] = 0x14A;
                if (gBattleFlags & 0x8000) {
                    n = BD314_ROW + 2;
#ifdef VERSION_JP
                    gSprites[9].x = -0x4C;
                    mode = 0x40001;
#else
                    mode = 0x40001;
                    gSprites[8].attribute = hi;
                    gSprites[9].x = -0x4C;
#endif
                }
            } else {
                Fighter_SetAnim(0, 8);
                gCamMode = D_800C8F14[D_800EE5B8[0].unk38][D_800EE5B8[0].unk3C];
                gSeRequest = D_800C8E5C;
            }
            gCamOrbit.unk0 = 0xC0;
            gCamOrbit.unk2 = 0x80;
#ifndef VERSION_JP
            if (n == 5) {
                gSprites[8].x = -0x68;
                gSprites[8].y = D_8009E404[0].unk2;
                gSprites[8].w = D_8009E404[0].unk4;
                gSprites[8].h = D_8009E404[0].unk6;
                gSprites[8].u += D_8009E404[0].unk8;
                gSprites[8].v += D_8009E404[0].unkA;
            }
#endif
            gSprites[9].y = D_8009E404[n].unk2;
            gSprites[9].w = D_8009E404[n].unk4;
            gSprites[9].h = D_8009E404[n].unk6;
            gSprites[9].u += D_8009E404[n].unk8;
            gSprites[9].v += D_8009E404[n].unkA;
            Snd_StopXa();
            Snd_PlayXa(mode);
            gBattleCtx.unk18[0] = 1;
            if (gCommands[1][gBattleRound] != 5) {
                for (n = 3; n >= 0; n--) {
                    gFxAction[n].unk0 = 0;
                }
            }
        }
        gCamOrbitMotion = 0;
        gBattleCtx.unk28 = gFighterStatus[6];
        gBattleCtx.unk2C = gFighterStatus[3];
        gBattleCtx.unk30 = gFighterStatus[4];
    }
    if (gBattleSetup[1] == 1) {
#ifndef VERSION_JP
        GsSortFastSprite(&gSprites[8], &gOt0[D_800972FC], 1);
#endif
        GsSortFastSprite(&gSprites[9], &gOt0[D_800972FC], 1);
    }
    i = ++D_8008D610[20];
    flags = gBattleFlags;
    if (flags & 0x4000) {
        if (i >= D_800EDBD4 + 40) {
            D_8008D610[21] = 0x80000000;
        }
        if (i >= 10 && BD314_SKIP_PAD) {
            gBattleFlags = flags | 0x02000000;
            gFlashMode = -1;
            gFxSeq[0] = -1;
            gFxSeq[1] = -1;
            for (n = 0; n < 6; n++) {
                gFxAction[n].unk0 = 0;
                gFxAction[n].unk2 = 0;
            }
            D_8008D664 = 0x80000000;
            gFighterAnim[6] = gFighterAnim[7] - 1;
        }
    } else if (gBattleSetup[1] == 1) {
        if (i >= 10) {
            if (BD314_SKIP_PAD || i >= D_8008D610[24]) {
                D_800EE5B8[0].unk34 = -1;
                D_800EE5B8[1].unk34 = -1;
                Fade_Start(0x10001, 0x20, 0x60000000, 0);
                gBattleFlags |= 0x80000;
            }
            if (((gBattleFlags & 0x80000) && D_8008A756 == 0) || D_8008D610[20] >= D_8008D610[24] + 10) {
                gBattleFlags &= ~0x80000;
                D_80084344 = -1;
                goto end;
            }
        }
    } else if (i >= D_800EDBC0 + 10) {
        gCamOrbitMotion = 0;
        gCamMode = 0x11;
        gCamOrbit.unk0 = 0x20;
        gCamOrbit.unk2 = 0x780;
        gBattleFlags = flags & ~0x80;
        gBattleFlags &= ~2;
        if (i == 0x14A) {
            rect.x = 0;
            rect.y = 0;
            rect.w = 0x140;
            rect.h = 0xF0;
            MoveImage(&rect, 0x1C0, 0);
            gBattleSetup[2] = -1;
        end:
            Snd_StopXa();
            gVibration[0].unk0 = -1;
            gVibration[1].unk0 = -1;
        }
    }
}
