#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

typedef struct {
    u8 pad0[8];
    u16 unk8;
    u16 unkA;
    void *unkC;
    u8 pad10[0x10];
} Info;

void func_80037CF0(void *arg0, Info *arg1);
void func_80046F18(Rect *arg0, void *arg1);
void func_80046C6C(s32 arg0);

/* US 0x8001B6AC */
void Text_LoadFontPage(u8 *arg0, s16 arg1, s16 arg2) {
    Info info;
    Rect rect;

    func_80037CF0(arg0 + 4, &info);
    rect.x = arg1;
    rect.y = arg2;
    rect.w = info.unk8;
    rect.h = info.unkA;
    func_80046F18(&rect, info.unkC);
    func_80046C6C(0);
}
