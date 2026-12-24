#include "sm.h"

void printf(char *);
void FntLoad(s32, s32);
s32 FntOpen(s32, s32, s32, s32, s32, s32);
void SetDumpFnt(s32);
void File_Load(char *, void *);
void Lzss_Decode(void *src, void *dst, void *stop);
void Text_Init(void);
void Text_LoadFont(void);
void Tim_LoadAt(void *, s32, s32, s32, s32);
void DrawSync(s32);

/* US 0x8009FEB8 */
void Town_Load(void) {
    u8 *base;
    s32 i;
    s32 ofs;
    u8 *dst;

    printf(D_8009D894);
    if (gSmScene.s.unk2 != 0) {
        FntLoad(0x380, 0x100);
        SetDumpFnt(FntOpen(0x10 - gScreenCenterX, 0x10 - gScreenCenterY, 0x100, 0xC8, 0, 0x200));
        File_Load(D_8009D898, PS1_ADDR(0x80160000));
        for (i = 0; i < 3; i++) {
            base = PS1_ADDR(0x80160000);
            ofs = ((s32 *)(base + 4))[i];
            dst = PS1_ADDR(0x80120000);
            dst += i * 0x8100;
            Lzss_Decode(ofs + base, dst, 0);
        }
        Text_Init();
        Text_LoadFont();
        for (i = 3; i < 11; i++) {
            base = PS1_ADDR(0x80160000);
            ofs = ((s32 *)(base + 4))[i];
            Lzss_Decode(ofs + base, PS1_ADDR(0x80120000), 0);
            Tim_LoadAt(PS1_ADDR(0x80120000), D_800E4A8C[i].x, D_800E4A8C[i].y, D_800E4A8C[i].w, D_800E4A8C[i].h);
            DrawSync(0);
        }
        gSmScene.s.unk2 = 0;
    }
    gSmScene.w = gBattleCtx[0];
    gSceneStep = gBattleCtx[1];
}
