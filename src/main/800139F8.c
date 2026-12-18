#include "common.h"

typedef struct {
    s32 vpx, vpy, vpz;
    s32 vrx, vry, vrz;
    s32 rz;
    void *super;
} GsRVIEW2;

typedef struct {
    s32 vx, vy, vz;
    u8 r, g, b;
} GsF_LIGHT;

typedef struct {
    s16 dqa;
    s32 dqb;
    u8 rfc, gfc, bfc;
} GsFOGPARAM;

void func_800372F0(s32 h);
void func_80037F40(GsRVIEW2 *v);
void func_80037320(s32 id, GsF_LIGHT *lt);
void func_80037990(s32 r, s32 g, s32 b);
void func_800378C0(s32 mode);
void func_80037940(GsFOGPARAM *fog);
extern s32 D_8008A788;
extern GsRVIEW2 D_8008A790;
extern GsF_LIGHT D_8008A9D8[3];
extern GsFOGPARAM D_800884C8;

/* US 0x800139F8 */
void func_800139F8(void) {
    D_8008A788 = 1000;
    func_800372F0(1000);
    D_8008A790.vpx = 0;
    D_8008A790.vpy = 0;
    D_8008A790.vpz = -0x400;
    D_8008A790.vrx = 0;
    D_8008A790.vry = 0;
    D_8008A790.vrz = 0;
    D_8008A790.rz = 0;
    D_8008A790.super = 0;
    func_80037F40(&D_8008A790);
    D_8008A9D8[0].vx = 0;
    D_8008A9D8[0].vy = 100;
    D_8008A9D8[0].vz = 0;
    D_8008A9D8[0].r = 0x80;
    D_8008A9D8[0].g = 0x80;
    D_8008A9D8[0].b = 0x80;
    func_80037320(0, &D_8008A9D8[0]);
    D_8008A9D8[1].vx = 0;
    D_8008A9D8[1].vy = 0;
    D_8008A9D8[1].vz = 100;
    D_8008A9D8[1].r = 0x80;
    D_8008A9D8[1].g = 0x80;
    D_8008A9D8[1].b = 0x80;
    func_80037320(1, &D_8008A9D8[1]);
    D_8008A9D8[2].vx = 1;
    D_8008A9D8[2].vy = 1;
    D_8008A9D8[2].vz = 1;
    D_8008A9D8[2].r = 0;
    D_8008A9D8[2].g = 0;
    D_8008A9D8[2].b = 0;
    func_80037320(2, &D_8008A9D8[2]);
    func_80037990(0x80, 0x80, 0x80);
    func_800378C0(0);
    D_800884C8.dqa = -D_8008A788 * 64 * 100 / D_8008A788;
    D_800884C8.dqb = 0x01400000;
    D_800884C8.bfc = 0;
    D_800884C8.gfc = 0;
    D_800884C8.rfc = 0;
    func_80037940(&D_800884C8);
}
