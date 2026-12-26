#include "sm.h"

/* TownMap_Enter, US JOB/SM.X 0x800A15A4. TownMap_Run (800A0040.c) calls it
 * with the place number. docs/town.md traces the scene. */

/* Functions in the US exe. */
void Snd_Unload(s32 mask);
void Snd_LoadBgm(s32 arg0);
void Snd_PlayBgm(s16 arg0);
void File_Load(char *name, u8 *dst);
void Tim_LoadBackground(s32 i);
u8 Lzss_Decode(void *src, void *dst, void *stop);
void Tim_LoadAt(u32 *tim, s32 x, s32 y, s32 cx, s32 cy);
void DrawSync(s32 arg0);
void GsGetTimInfo(u32 *tim, GsIMAGE *image);
/* Functions in this overlay. */
void Wager_PickOpponents(void);

void TownMap_Enter(s32 place) {
    GsIMAGE image;
    s32 i;
    s32 j;
    s32 next;
    u8 *base;

    for (j = 1; j < 8; j++) {
        gSceneState[j] = 0;
    }
    Snd_Unload(4);
    switch (place) {
    case 2:
        gSave[0].unk238 &= ~1;
        Wager_PickOpponents();
        next = 0x1000C;
        break;
    case 5:
        gSmScene.w = 0x1000D;
        gSave[0].unk238 &= ~1;
        return;
    case 4:
        gSave[0].unk238 &= ~1;
        Snd_LoadBgm(6);
        Snd_PlayBgm(0);
        next = 0x1000E;
        break;
    case 1:
        gSave[0].unk238 &= ~1;
        Snd_LoadBgm(4);
        Snd_PlayBgm(0);
        File_Load(gWeaponShopPicturesFile, PS1_ADDR(0x80160000));
        gSmScene.w = 0x10009;
        return;
    case 6:
        gSmScene.w = 0x1000F;
        gSave[0].unk238 &= ~1;
        return;
    case 3:
        Snd_LoadBgm(5);
        Snd_PlayBgm(0);
        File_Load(gJunkShopPicturesFile, PS1_ADDR(0x80160000));
        next = 0x1000A;
        break;
    case 0:
#ifdef VERSION_JP
        /* JP draws one panel with a fixed rectangle and has no loop. */
        gSave[0].unk238 &= ~1;
        Snd_LoadBgm(7);
        Snd_PlayBgm(0);
        File_Load(gHomePicturesFile, PS1_ADDR(0x80160000));
        Tim_LoadBackground(gTownBackgrounds[0]);
        base = PS1_ADDR(0x80160000);
        Lzss_Decode(((s32 *)base)[2] + base, PS1_ADDR(0x80120000), 0);
        Tim_LoadAt(PS1_ADDR(0x80120000), 0x280, 0, 0x2C0, 0x1F1);
        DrawSync(0);
        Lzss_Decode(((s32 *)base)[3] + base, PS1_ADDR(0x80120000), 0);
        Tim_LoadAt(PS1_ADDR(0x80120000), 0x280, 0x100, 0x280, 0x1C0);
        DrawSync(0);
        GsGetTimInfo(PS1_ADDR(0x80120004), &image);
        gTextures[0].mode = image.pmode;
        gTextures[0].x = 0x280;
        gTextures[0].y = 0x100;
        gTextures[0].cx = 0x280;
        gTextures[0].cy = 0x1C0;
        gSmScene.w = 0x10002;
        return;
#else
        gSave[0].unk238 &= ~1;
        Snd_LoadBgm(7);
        base = PS1_ADDR(0x80160000);
        i = 0;
        Snd_PlayBgm(i);
        File_Load(gHomePicturesFile, base);
        Tim_LoadBackground(gTownBackgrounds[0]);
        Lzss_Decode(((s32 *)base)[2] + base, PS1_ADDR(0x80120000), 0);
        Tim_LoadAt(PS1_ADDR(0x80120000), 0x280, i, 0x2C0, 0x1F1);
        DrawSync(i);
        for (; i < 3; i++) {
            base = PS1_ADDR(0x80160000);
            Lzss_Decode(((s32 *)base)[i + 3] + base, PS1_ADDR(0x80120000), 0);
            Tim_LoadAt(PS1_ADDR(0x80120000), gHomePictureRects[i].x, gHomePictureRects[i].y, gHomePictureRects[i].w, gHomePictureRects[i].h);
            DrawSync(0);
            GsGetTimInfo(PS1_ADDR(0x80120004), &image);
            gTextures[i].mode = image.pmode;
            gTextures[i].x = gHomePictureRects[i].x;
            gTextures[i].y = gHomePictureRects[i].y;
            gTextures[i].cx = gHomePictureRects[i].w;
            gTextures[i].cy = gHomePictureRects[i].h;
        }
        next = 0x10002;
        break;
#endif
    case 7:
        gSave[0].unk238 &= ~1;
        Snd_LoadBgm(3);
        Snd_PlayBgm(0);
        File_Load(gLabPicturesFile, PS1_ADDR(0x80160000));
        gSmScene.w = 0x1000B;
        return;
    default:
        next = 0x10002;
        break;
    }
    gSmScene.w = next;
}
