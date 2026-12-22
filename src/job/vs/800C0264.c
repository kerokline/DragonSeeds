#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

typedef struct {
    u32 length;
    u32 *org;
    u32 offset;
    u32 point;
    u32 *tag;
} OrderingTable;

typedef struct {
    u8 pad0[0x18];
    s32 t[3];
    u8 pad24[0x2C];
} Struct_Mat;

typedef struct {
    u8 pad0[0x18];
    s32 y;
    s32 z;
} Struct_Vec;

typedef struct {
    u8 pad0[0xC];
} Struct_DrArea;

void GsInitCoordinate2(s32 arg0, Struct_Mat *arg1);
s32 rcos(s32 arg0);
s32 rsin(s32 arg0);
void GsGetLs(Struct_Mat *arg0, Struct_Vec *arg1);
void SetDrawArea(Struct_DrArea *arg0, Rect *arg1);
void AddPrim(u32 *arg0, Struct_DrArea *arg1);

extern s32 D_8008D610[];
extern s32 D_800FBA10[];
extern s32 D_8008D62C;
extern Rect D_800EF0F0;
extern u16 D_8009D778[][2];
extern s16 D_800972FC;
extern Struct_DrArea D_800EF0D0[];
extern Struct_DrArea D_800FB9E8[];
extern OrderingTable gOt0[];
extern u16 D_8008A848;

/* US 0x800C0264. JP (JP disc) sets the rect fields in field order: x, y,
   w, h. The effect is the same. */
void Battle_ClipFloorToHorizon(void) {
    Struct_Vec v;
    Struct_Mat m;
    s32 a;
    s32 c;

    GsInitCoordinate2(0, &m);
    c = rcos(D_8008D610[5] + 0x800);
    m.t[1] = 0x104;
    m.t[0] = ((c * 0x10CC) >> 12) + D_800FBA10[3];
    m.t[2] = ((rsin(D_8008D610[5] + 0x800) * 0x10CC) >> 12) + D_800FBA10[5];
    GsGetLs(&m, &v);
    if (v.z != 0) {
        a = v.y * 500 / v.z;
    } else {
        a = D_8008D610[7];
    }
    if (a < -120) {
        a = -120;
    }
    if (a > 120) {
        a = 120;
    }
    D_8008D62C = a;
    D_800EF0F0.x = 0;
#ifdef VERSION_JP
    D_800EF0F0.y = D_8009D778[D_800972FC][0] + a + 120;
#endif
    D_800EF0F0.w = 320;
    D_800EF0F0.h = 120 - a;
#ifndef VERSION_JP
    D_800EF0F0.y = D_8009D778[D_800972FC][0] + a + 120;
#endif
    SetDrawArea(&D_800EF0D0[D_800972FC], &D_800EF0F0);
    AddPrim(gOt0[D_800972FC].org + D_8008A848 + 1, &D_800EF0D0[D_800972FC]);
    D_800EF0F0.x = 0;
#ifdef VERSION_JP
    D_800EF0F0.y = D_8009D778[D_800972FC][0];
#endif
    D_800EF0F0.w = 320;
    D_800EF0F0.h = 240;
#ifndef VERSION_JP
    D_800EF0F0.y = D_8009D778[D_800972FC][0];
#endif
    SetDrawArea(&D_800FB9E8[D_800972FC], &D_800EF0F0);
    AddPrim(gOt0[D_800972FC].org + D_8008A848 - 1, &D_800FB9E8[D_800972FC]);
}
