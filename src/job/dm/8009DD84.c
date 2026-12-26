#include "dm.h"

void Snd_Unload(s32);
void Snd_LoadBgm(s32);
void File_Load(char *, void *);
void Lzss_Decode(void *src, void *dst, u8 *arg2);
void Text_Init(void);
void Text_LoadFont(void);
void Tim_LoadAt(void *, s32, s32, s32, s32);
void Tim_LoadEntryAt(s32, s32, s32, s32, s32);
void DrawSync(s32);
void FntLoad(s32, s32);
s32 FntOpen(s32, s32, s32, s32, s32, s32);
void SetDumpFnt(s32);

/* US 0x8009DD84 (JOB/DM.X) */
void Title_Load(void) {
    u8 *base;
    s32 i;
    s32 ofs;
    u8 *dst;

    if (gLogoShown == 0) {
        gLogoShown = 1;
        gDmModeState.w = 0x1000D;
        return;
    }
    Snd_Unload(4);
    Snd_LoadBgm(6);
    File_Load(gTitlePicturesFile, PS1_ADDR(0x80160000));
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
        Tim_LoadAt(PS1_ADDR(0x80120000), gTitlePicturePlaces[i].x, gTitlePicturePlaces[i].y, gTitlePicturePlaces[i].w, gTitlePicturePlaces[i].h);
        DrawSync(0);
    }
    Tim_LoadEntryAt(0x13, 0x340, 0xC0, 0x3B0, 0x1EF);
    FntLoad(0x380, 0x100);
    SetDumpFnt(FntOpen(0x10 - gScreenCenterX, 0x10 - gScreenCenterY, 0x100, 0xC8, 0, 0x200));
    if (gAttractSkip.returnToTitleMenu != 0) {
        gAttractSkip.attractSkip = 0;
        gAttractSkip.returnToTitleMenu = 0;
        gDmModeState.w = 0x10007;
    } else {
        gDmModeState.w = 0x10002;
    }
}
