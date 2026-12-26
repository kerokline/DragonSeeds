#include "dm.h"

void FntLoad(s32, s32);
s32 FntOpen(s32, s32, s32, s32, s32, s32);
void SetDumpFnt(s32);
void File_Load(char *, void *);
void Lzss_Decode(void *src, void *dst, u8 *arg2);
void Text_Init(void);
void Text_LoadFont(void);
void Tim_LoadAt(void *, s32, s32, s32, s32);
void DrawSync(s32);

/* US 0x800A55F8 (JOB/DM.X) */
void NewGame_LoadPictures(void) {
    u8 *base;
    s32 i;
    s32 ofs;
    u8 *dst;

    FntLoad(0x380, 0x100);
    SetDumpFnt(FntOpen(0x10 - gScreenCenterX, 0x10 - gScreenCenterY, 0x100, 0xC8, 0, 0x200));
    File_Load(gNewGamePicturesFile, PS1_ADDR(0x80160000));
    for (i = 0; i < 3; i++) {
        base = PS1_ADDR(0x80160000);
        ofs = ((s32 *)(base + 4))[i];
        dst = PS1_ADDR(0x80120000);
        dst += i * 0x8100;
        Lzss_Decode(ofs + base, dst, 0);
    }
    Text_Init();
    Text_LoadFont();
    for (i = 3; i < 10; i++) {
        base = PS1_ADDR(0x80160000);
        ofs = ((s32 *)(base + 4))[i];
        Lzss_Decode(ofs + base, PS1_ADDR(0x80120000), 0);
        Tim_LoadAt(PS1_ADDR(0x80120000), gNewGamePicturePlaces[i].x, gNewGamePicturePlaces[i].y, gNewGamePicturePlaces[i].w, gNewGamePicturePlaces[i].h);
        DrawSync(0);
    }
    File_Load(gNewGameScenesFile, PS1_ADDR(0x80160000));
}
