#include "common.h"

typedef struct {
    s32 x, y;
    s32 w, h;
} Rect32;

typedef struct {
    s32 unk0;
    s32 unk4;
} S3858;

void Snd_Unload(s32);
void Snd_LoadBgm(s32);
void File_Load(char *, s32);
void Lzss_Decode(s32 src, s32 dst, s32 arg2);
void Text_Init(void);
void Text_LoadFont(void);
void Tim_LoadAt(s32, s32, s32, s32, s32);
void Tim_LoadEntryAt(s32, s32, s32, s32, s32);
void func_80046C6C(s32);
void func_80045EB0(s32, s32);
s32 func_80045F50(s32, s32, s32, s32, s32, s32);
void func_80045E70(s32);
extern s32 gLogoShown;
extern s32 gDmModeState;
extern s32 D_80086438;
extern s32 D_8008643C;
extern S3858 gAttractSkip;
extern char D_8009D854[];
extern Rect32 D_800AFCCC[];

/* US 0x8009DD84 (JOB/DM.X) */
void Title_Load(void) {
    u8 *base;
    s32 i;
    s32 dst;
    s32 src;

    if (gLogoShown == 0) {
        gLogoShown = 1;
        gDmModeState = 0x1000D;
        return;
    }
    Snd_Unload(4);
    Snd_LoadBgm(6);
    File_Load(D_8009D854, 0x80160000);
    i = 0;
    base = (u8 *)0x80160000;
    for (; i < 3; i++) {
        src = ((s32 *)(base + 4))[i];
        src += (s32)base;
        dst = 0x80120000;
        dst += i * 0x8100;
        Lzss_Decode(src, dst, 0);
    }
    Text_Init();
    Text_LoadFont();
    i = 3;
    base = (u8 *)0x80160000;
    for (; i < 7; i++) {
        Lzss_Decode(((s32 *)(base + 4))[i] + (s32)base, 0x80120000, 0);
        Tim_LoadAt(0x80120000, D_800AFCCC[i].x, D_800AFCCC[i].y, D_800AFCCC[i].w, D_800AFCCC[i].h);
        func_80046C6C(0);
    }
    Tim_LoadEntryAt(0x13, 0x340, 0xC0, 0x3B0, 0x1EF);
    func_80045EB0(0x380, 0x100);
    func_80045E70(func_80045F50(0x10 - D_80086438, 0x10 - D_8008643C, 0x100, 0xC8, 0, 0x200));
    if (gAttractSkip.unk4 != 0) {
        gAttractSkip.unk0 = 0;
        gAttractSkip.unk4 = 0;
        gDmModeState = 0x10007;
    } else {
        gDmModeState = 0x10002;
    }
}
