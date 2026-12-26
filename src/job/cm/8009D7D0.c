#include "cm.h"

void File_Load(void *arg0, void *arg1);
void Lzss_Decode(void *src, void *dst, u8 *arg2);
void Snd_LoadBgm(s32 arg0);
void Snd_Unload(s32 arg0);
void Snd_PlayBgm(s32 arg0);
void Tim_LoadAt(void *arg0, s32 x, s32 y, s32 w, s32 h);
void Text_Init(void);
void Text_LoadFont(void);
void SetDumpFnt(s32 arg0);
void FntLoad(s32 arg0, s32 arg1);
s32 FntOpen(s32 x, s32 y, s32 w, s32 h, s32 a, s32 b);
void DrawSync(s32 arg0);

/* US 0x8009D7D0 (JOB/CM.X) */
void Team_Load(void) {
    u8 *base;
    s32 i;
    s32 ofs;
    u8 *dst;

    if (gCmStep.s.unk2 != 0) {
        Snd_Unload(4);
        Snd_LoadBgm(0xB);
        File_Load(gTeamPicturesFile, PS1_ADDR(0x80160000));
        for (i = 0; i < 3; i++) {
            base = PS1_ADDR(0x80160000);
            ofs = ((s32 *)(base + 4))[i];
            dst = PS1_ADDR(0x80120000);
            dst += i * 0x8100;
            Lzss_Decode(ofs + base, dst, 0);
        }
        Text_Init();
        Text_LoadFont();
        for (i = 3; i < 7; i++) {
            base = PS1_ADDR(0x80160000);
            ofs = ((s32 *)(base + 4))[i];
            Lzss_Decode(ofs + base, PS1_ADDR(0x80120000), 0);
            Tim_LoadAt(PS1_ADDR(0x80120000), gPictureRects[i].x, gPictureRects[i].y, gPictureRects[i].w, gPictureRects[i].h);
            DrawSync(0);
        }
        FntLoad(0x380, 0x100);
        SetDumpFnt(FntOpen(0x10 - gScreenCenterX, 0x10 - gScreenCenterY, 0x100, 0xC8, 0, 0x200));
        gCmStep.s.unk2 = 0;
    }
    Snd_PlayBgm(0);
    gCmStep.w = gBattleCtx[0];
}
