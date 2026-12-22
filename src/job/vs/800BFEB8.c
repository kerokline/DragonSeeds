#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Struct_80092170;

typedef struct {
    u8 unk0[20];
} Struct_8005AC58;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Struct_800EDBA8;

void Tex_SetSprite(s32 arg0, Struct_80092170 *arg1, s32 arg2, s32 arg3);
void GsSortFastSprite(Struct_80092170 *arg0, Struct_8005AC58 *arg1, s32 arg2);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_StopXa(void);

extern Struct_80092170 gSprites;
extern s16 D_800972FC;
extern Struct_8005AC58 gOt0[];
extern s32 gPadPressed;
extern s32 D_800EDBA0;
extern s32 gFlashMode;
extern s16 D_80084344;
extern s32 D_800884A4;
extern Struct_800EDBA8 gVibration;

/* US 0x800BFEB8 */
void Battle_UpdateDemo(void) {
    s32 t;

#ifdef VERSION_JP
    Tex_SetSprite(9, &gSprites, 0, 0);
#else
    Tex_SetSprite(7, &gSprites, 0, 0);
#endif
    gSprites.unk4 = -0x8C;
    gSprites.unk6 = 0x54;
    gSprites.unk8 = 0x70;
    gSprites.unkA = 0x10;
    GsSortFastSprite(&gSprites, &gOt0[D_800972FC], 1);
#ifdef VERSION_JP
    if (gPadPressed & 0x08000800) {
#else
    if (gPadPressed != 0) {
#endif
        D_800EDBA0 = 0x708;
    }
    if (D_800EDBA0 == 0x708) {
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        gFlashMode = -1;
    }
#ifdef VERSION_JP
    if (D_800EDBA0 >= 0x713) {
#else
    t = D_800EDBA0;
    if (t >= 0x708) {
        gFlashMode = -1;
    }
    if (t >= 0x713) {
#endif
        D_80084344 = -1;
        D_800884A4 = -1;
        Snd_StopXa();
        gVibration.unk0 = -1;
        gVibration.unk8 = -1;
    }
    D_800EDBA0++;
}
