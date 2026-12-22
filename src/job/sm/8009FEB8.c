#include "common.h"

typedef struct {
    s16 x, y, w, h;
} Rect8;

void func_8004A140(char *);
void func_80045EB0(s32, s32);
s32 func_80045F50(s32, s32, s32, s32, s32, s32);
void func_80045E70(s32);
void File_Load(char *, s32);
void Lzss_Decode(s32 src, s32 dst, s32 arg2);
void Text_Init(void);
void Text_LoadFont(void);
void Tim_LoadAt(s32, s32, s32, s32, s32);
void func_80046C6C(s32);

extern char D_8009D894[];
extern char D_8009D898[];
extern s16 D_8008A77A;
extern s32 D_80086438;
extern s32 D_8008643C;
extern Rect8 D_800E4A8C[];
extern s32 gBattleCtx[];
extern s32 D_8008A778;
extern s32 gSceneStep;

/* US 0x8009FEB8 */
void Town_Load(void) {
    u8 *base;
    s32 i;
    s32 dst;
    s32 src;

    func_8004A140(D_8009D894);
    if (D_8008A77A != 0) {
        func_80045EB0(0x380, 0x100);
        func_80045E70(func_80045F50(0x10 - D_80086438, 0x10 - D_8008643C, 0x100, 0xC8, 0, 0x200));
        i = 0;
        base = (u8 *)0x80160000;
        File_Load(D_8009D898, (s32)base);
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
        for (; i < 11; i++) {
            Lzss_Decode(((s32 *)(base + 4))[i] + (s32)base, 0x80120000, 0);
            Tim_LoadAt(0x80120000, D_800E4A8C[i].x, D_800E4A8C[i].y, D_800E4A8C[i].w, D_800E4A8C[i].h);
            func_80046C6C(0);
        }
        D_8008A77A = 0;
    }
    D_8008A778 = gBattleCtx[0];
    gSceneStep = gBattleCtx[1];
}
