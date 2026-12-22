#include "common.h"

typedef struct {
    s16 x, y, w, h;
} Rect16;

void File_Load(void *arg0, void *arg1);
void Lzss_Decode(void *src, void *dst, s32 arg2);
void Snd_LoadBgm(s32 arg0);
void Snd_LoadSeBank(s32 arg0, s32 arg1);
void Snd_Unload(s32 arg0);
void Snd_PlayBgm(s32 arg0);
void Tim_LoadAt(void *arg0, s32 x, s32 y, s32 w, s32 h);
void Text_Init(void);
void Text_LoadFont(void);
void func_80045E70(s32 arg0);
void func_80045EB0(s32 arg0, s32 arg1);
s32 func_80045F50(s32 x, s32 y, s32 w, s32 h, s32 a, s32 b);
void func_80046C6C(s32 arg0);

extern s32 D_80086438;
extern s32 D_8008643C;
extern s32 gVmStep;
extern u8 D_8009D718[];
extern s16 D_8008A786;
extern s32 gBattleCtx;
extern Rect16 gPictureRects[];

/* US 0x8009D9A4 (JOB/VM.X) */
void Duel_Load(void) {
    u8 *base;
    s32 i;
    s32 dst;
    s32 src;

    if (D_8008A786 != 0) {
        Snd_Unload(7);
        Snd_LoadSeBank(1, 2);
        Snd_LoadBgm(0xB);
        File_Load(D_8009D718, (void *)0x80160000);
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
        for (; i < 7; i++) {
            Lzss_Decode((void *)(((s32 *)(base + 4))[i] + (s32)base), (void *)0x80120000, 0);
            Tim_LoadAt((void *)0x80120000, gPictureRects[i].x, gPictureRects[i].y, gPictureRects[i].w, gPictureRects[i].h);
            func_80046C6C(0);
        }
        func_80045EB0(0x380, 0x100);
        func_80045E70(func_80045F50(0x10 - D_80086438, 0x10 - D_8008643C, 0x100, 0xC8, 0, 0x200));
        D_8008A786 = 0;
    }
    Snd_PlayBgm(0);
    gVmStep = gBattleCtx;
}
