#include "common.h"

typedef struct {
    s16 x, y;
    s16 w, h;
} RECT;

void StoreImage(RECT *rect, u32 *p);
s32 DrawSync(s32 mode);
s32 printf(u8 *fmt, ...);
s32 sprintf(u8 *buf, u8 *fmt, ...);
s32 open(u8 *name, s32 mode);
s32 write(s32 fd, void *buf, s32 n);
s32 close(s32 fd);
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
        StoreImage(&rect, (u32 *)0x80600000);
    } else {
        rect.x = 0;
        rect.y = 0xF0;
        rect.w = 0x140;
        rect.h = 0xF0;
        StoreImage(&rect, (u32 *)0x80600000);
    }
    DrawSync(0);
    sprintf(name, D_80010B78, D_80051EE8);
    fd = open(name, 0x202);
    if (fd == -1) {
        printf(D_80010B90);
        return;
    }
    write(fd, D_80051ED4, 0x14);
    write(fd, (void *)0x80600000, 0x25800);
    close(fd);
    D_80051EE8++;
    printf(D_80010BA4, name);
}
