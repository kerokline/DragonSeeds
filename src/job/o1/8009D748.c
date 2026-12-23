#include "o1.h"
#include "exe.h"

/* The JP exe has a shorter layout of this struct: the fields are 0x10
   lower, and an element is 0xD80 bytes, not 0x1000 (JP disc). */
#ifdef VERSION_JP
#define O1_SAVE gSave
#define O1_TEXT_ARG 0x72
#else
/* O1 has no symbol for the array base; retail references 0x80084670 (base + 0x320). */
#define O1_SAVE ((SaveData *)(D_80084670 - 0x320))
#define O1_TEXT_ARG 0x82
#endif

void Box_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7,
                   s32 arg8);
void Dlg_InitWindow(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void File_Load(void *arg0, void *arg1);
void Lzss_Decode(void *src, void *dst, s32 arg2);
void Snd_LoadBgm(s32 arg0);
void Snd_Unload(s32 arg0);
void Snd_PlayBgm(s32 arg0);
void Tim_LoadAt(void *arg0, s32 x, s32 y, s32 w, s32 h);
void Text_Init(void);
void Text_LoadFont(void);
void DrawSync(s32 arg0);
void Mem_Clear(void *arg0, s32 arg1);
void Portrait_Load(s32 arg0);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Portrait_Draw(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void GsSortPoly(GsSPRITE *arg0, GsOT *arg1, s32 arg2);
void Snd_FadeBgm(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_StopBgm(s32 arg0);
void GsSortSprite(GsSPRITE *arg0, GsOT *arg1, s32 arg2);

/* US 0x8009D748 (JOB/O1.X) */
void Story_RunAfterBattle(void) {
    u8 *base;
    s32 i;
    s32 dst;
    s32 src;

    if (gStoryState.s.unk2 != 0) {
        for (src = 14; src >= 0; src--) {
            D_8009E738[src] = 0;
        }
        gStorySceneStep = 0;
        Box_Set(0, 0x60000000, -0xA0, 0x34, 0x140, 0x44, 0x96, 0x32, 0);
        Box_Set(1, 0x60000000, -4, -0x6C, 0x98, 0x18, 0x96, 0x32, 0);
        Box_Set(2, 0x60000000, -0xA0, -0x78, 0x140, 0xF0, 0x96, 0x32, 0);
        Box_Set(3, 0x60000000, -0xA0, -0x78, 0x140, 0xF0, 0x96, 0x32, 0);
        Dlg_InitWindow(0, 0xAC, 0x140, 0x44);
        Sprite_Set(4, 0, 0x300, 0x100, 0, 0xC0, 0xD0, 0x10, 0x10, 0, 0, 0x380, 0x1E4);
        Sprite_Set(6, 1, 0x240, 0x100, 0x1000000, 0, 0, 0x80, 0x20, 0, 0, 0x2C0, 0x1F2);
        Sprite_Set(7, 1, 0x1C0, 0x100, 0x1000000, 0x90, 0x10, 0xB0, 0xE0, 0, 0, 0x2C0, 0x1F2);
        Sprite_Set(8, 2, 0x1C0, 0, 0x2000000, 0, 0, 0x100, 0xF0, 0, 0, 0x380, 0x1E4);
        Sprite_Set(9, 2, 0x2C0, 0, 0x2000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x380, 0x1E4);
        Snd_Unload(4);
        Snd_LoadBgm(0);
        Snd_PlayBgm(0);
        File_Load("DT\\S2.DAT", (void *)0x80160000);
        i = 0;
        base = (u8 *)0x80160000;
        for (; i < 3; i++) {
            src = ((s32 *)(base + 4))[i];
            src += (s32)base;
            dst = 0x80120000;
            dst += i * 0x8100;
            Lzss_Decode((void *)src, (void *)dst, 0);
        }
        Text_Init();
        Text_LoadFont();
        i = 3;
        base = (u8 *)0x80160000;
        for (; i < 4; i++) {
            src = ((s32 *)(base + 4))[i];
            src += (s32)base;
            Lzss_Decode((void *)src, (void *)0x80120000, 0);
            Tim_LoadAt((void *)0x80120000, D_8009E6AC[i].x, D_8009E6AC[i].y, D_8009E6AC[i].w, D_8009E6AC[i].h);
            DrawSync(0);
        }
        Mem_Clear(O1_SAVE[0].unk320, O1_TEXT_ARG);
        Mem_Clear(O1_SAVE[1].unk320, O1_TEXT_ARG);
        O1_SAVE[0].unk228[0] = 0xC9;
        O1_SAVE[0].unk228[1] = 1;
        O1_SAVE[0].unk228[2] = 1;
        O1_SAVE[0].unk228[3] = 6;
        O1_SAVE[0].unk224 = 0xC8;
        gStoryState.s.unk2 = 0;
    }
    switch (gStorySceneStep) {
    case 0:
        Portrait_Load(4);
        Snd_Unload(4);
        Snd_LoadBgm(1);
        Snd_PlayBgm(0);
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        gStorySceneStep++;
    case 1:
        if (gFade.unk6 == 0) {
            gStorySceneStep++;
        }
        break;
    case 2:
        D_8009E738[4] = 0;
        D_8009E738[6] = 0xB0;
        gSprites[5].x = -0xA0;
        gSprites[6].x = 0x60;
        gStorySceneStep++;
    case 3:
        if (D_8009E738[6] > 0) {
#ifndef VERSION_JP
            /* JP has no test of gPadPaused. */
            if (gPadPaused == 0)
#endif
            {
                D_8009E738[6] -= 0x10;
            }
        } else {
            D_8009E738[6] = 0;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(D_8009E738[6] - 8, -0x68, D_8009E738[2], 0x38);
#ifndef VERSION_JP
        if (gPadPaused == 0)
#endif
        {
            D_8009E738[4]++;
        }
        if (D_8009E738[4] >= 30) {
            gStorySceneStep++;
        }
        break;
    case 4:
        Dlg_Reset();
        Sprite_Set(4, 0, 0x300, 0x100, 0, 0xC0, 0xD0, 0x10, 0x10, 0, 0, 0x380, 0x1E4);
        Sprite_Set(8, 2, 0x1C0, 0, 0x2000000, 0, 0, 0x100, 0xF0, 0, 0, 0x380, 0x1E4);
        Sprite_Set(9, 2, 0x2C0, 0, 0x2000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x380, 0x1E4);
        gStorySceneStep++;
    case 5:
        Dlg_DrawPages(gStoryText, 8, 0xB0);
        Dlg_DrawPageIcon(4);
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8009E738[2], 0x38);
        GsSortPoly((GsSPRITE *)&D_80092078, &gOt0[D_800972FC], 4);
        if (gDlgWork.unk18 == -1) {
            gStorySceneStep++;
        }
        break;
    case 6:
        Fade_Start(0x10001, 0x20, 0x50000000, 0);
        Snd_FadeBgm(1, 0, 0x10E, 0x1E);
        gStorySceneStep++;
    case 7:
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8009E738[2], 0x38);
        if (gFade.unk6 == 0) {
            Snd_StopBgm(0);
            gNowLoading = 1;
            gStorySceneStep++;
        }
        break;
    default:
        gStoryState.w = 0x10006;
        break;
    }
    for (src = 0; src < 2; src++) {
        GsSortSprite(&gSprites[src + 8], &gOt3[D_800972FC], 1);
    }
}
