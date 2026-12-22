#include "common.h"

typedef struct {
    s16 x, y;
    s16 w, h;
} RECT;

void func_80046F78(RECT *rect, u32 *p);
s32 func_80046C6C(s32 mode);
s32 func_8004A140(u8 *fmt, ...);
s32 func_8004AAD0(u8 *buf, u8 *fmt, ...);
s32 func_8004B5B0(u8 *name, s32 mode);
s32 func_8004B5E0(s32 fd, void *buf, s32 n);
s32 func_8004B5F0(s32 fd);
extern u8 D_80010B78[];
extern u8 D_80010B90[];
extern u8 D_80010BA4[];
extern u8 D_80051ED4[];
extern s32 D_80051EE8;
extern s16 D_800972FC;

/* US 0x80019890 */
void Debug_SaveScreenshot(void) {
    RECT rect;
    u8 name[32];
    s32 fd;

    if (D_800972FC == 0) {
        rect.x = 0;
        rect.y = 0;
        rect.w = 0x140;
        rect.h = 0xF0;
        func_80046F78(&rect, (u32 *)0x80600000);
    } else {
        rect.x = 0;
        rect.y = 0xF0;
        rect.w = 0x140;
        rect.h = 0xF0;
        func_80046F78(&rect, (u32 *)0x80600000);
    }
    func_80046C6C(0);
    func_8004AAD0(name, D_80010B78, D_80051EE8);
    fd = func_8004B5B0(name, 0x202);
    if (fd == -1) {
        func_8004A140(D_80010B90);
        return;
    }
    func_8004B5E0(fd, D_80051ED4, 0x14);
    func_8004B5E0(fd, (void *)0x80600000, 0x25800);
    func_8004B5F0(fd);
    D_80051EE8++;
    func_8004A140(D_80010BA4, name);
}
