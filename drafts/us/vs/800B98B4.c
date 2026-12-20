/* 139 diffs; first: register allocation (gBattleSetup base s2 vs retail s0, gSave base s0 vs s2), then loop bodies: retail keeps n = *p through the pointer register and has a trailing p -= 4 after loops 3 and 4. */
#include "common.h"

/* View of gSave at a record: records are 0x82 bytes, players 0x1000. */
typedef struct {
    u8 pad0[0x38F];
    u8 unk38F;
    u8 pad390[5];
    u8 unk395;
    u8 pad396[6];
    s16 unk39C;
    s16 unk39E;
    u8 pad3A0[0x1000 - 0x3A0];
    u8 pad1000[0x38F];
    u8 unk138F;
    u8 pad1390[5];
    u8 unk1395;
    u8 pad1396[6];
    s16 unk139C;
    s16 unk139E;
} Rec;

typedef struct {
    u8 unk0[0x82];
} Rec82;

#define REC(idx) ((Rec *)((u8 *)&gSave + (idx) * 0x82))
#define RECI(pl, idx) ((Rec *)((u8 *)&gSave + (idx) * 0x82 + (pl) * 0x1000))

void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800168F4(void *arg0, void *arg1);
void func_80016AE0(void *arg0, void *arg1, s32 arg2);
void func_800189FC(s32 arg0, s32 arg1);
void func_80018BBC(s32 arg0);
void func_8001A098(void *arg0, s32 arg1, s32 arg2);

extern s16 gBattleSetup[];
extern u8 D_80084346;
extern s16 D_80084348;
extern s16 D_8008434A;
extern Rec82 gSave;
extern u8 D_8009E2B0[];
extern u8 D_8009E2BC[];
extern u8 D_8009E2CC[];
extern u8 D_8009E2D8[];
extern u8 D_8009E2E4[];
extern s32 D_800C7970[];
extern s32 D_800C7980[];
extern s32 D_800C7988[][11];
extern s32 D_800C7B40[][11];
extern void *D_800C7EB0[];
extern s32 D_800EDC00;
extern s32 D_800F0518;
extern s32 D_800FB9E0;

#define BUF ((u32 *)0x801B1000)

/* US 0x800B98B4 */
void func_800B98B4(void) {
    Rec *r;
    u32 *p;
    u32 *q;
    s32 n;
    s32 i;

    Fade_Start(0x10001, 0x7F, 0x60000000, 0);
    func_80018BBC(7);
    func_800189FC(2, 1);
    r = REC(gBattleSetup[4]);
    n = r->unk39C;
    if (n >= 10) {
        n -= 10;
    }
    func_800189FC(D_800C7988[n][r->unk39E], 2);
    r = REC(gBattleSetup[5]);
    n = r->unk139C;
    if (n >= 10) {
        n -= 10;
    }
    p = BUF;
    func_800189FC(D_800C7988[n][r->unk139E], 3);

    func_800168F4(D_8009E2B0, BUF);
    n = *p;
    for (i = 0; n > 0; i++) {
        p++;
        func_80016AE0((u8 *)BUF + *p, (void *)0x80160000, 0);
        func_8001A098((void *)0x80160000, 0, i);
        n--;
    }

    func_800168F4(D_8009E2BC, BUF);
    p = BUF;
    n = *p;
    for (p++; n > 0; p++) {
        n--;
        func_80016AE0((u8 *)BUF + *p, (void *)0x80160000, 0);
        func_8001A098((void *)0x80160000, 0, 0x13);
    }

    D_800FB9E0 = D_80084346;
    p = BUF;
    func_800168F4(D_800C7EB0[D_80084346], BUF);
    n = *p;
    for (p++; n > 0; p++) {
        n--;
        func_80016AE0((u8 *)BUF + *p, (void *)0x80160000, 0);
        func_8001A098((void *)0x80160000, 0, 0x13);
    }

    p = BUF + 3;
    r = REC(D_80084348);
    func_800168F4((void *)D_800C7B40[r->unk39C][r->unk39E], BUF);
    n = BUF[0];
    func_80016AE0((u8 *)BUF + BUF[1], (void *)0x80110000, 0);
    func_80016AE0((u8 *)BUF + BUF[2], (void *)0x8011EFA0, 0);
    func_80016AE0((u8 *)BUF + *p, (void *)0x801A2000, 0);
    for (p++; n >= 4; p++) {
        n--;
        func_80016AE0((u8 *)BUF + *p, (void *)0x801B0000, 0);
        func_8001A098((void *)0x801B0000, 0, 0x13);
    }

    p = BUF + 3;
    r = REC(D_8008434A);
    func_800168F4((void *)D_800C7B40[r->unk139C][r->unk139E], BUF);
    n = BUF[0];
    func_80016AE0((u8 *)BUF + BUF[1], (void *)0x80158DA0, 0);
    func_80016AE0((u8 *)BUF + BUF[2], (void *)0x80167D40, 0);
    for (p++; n >= 4; p++) {
        n--;
        func_80016AE0((u8 *)BUF + *p, (void *)0x801B0000, 0);
        func_8001A098((void *)0x801B0000, 1, 0x13);
    }

    func_800168F4(D_8009E2CC, BUF);
    for (i = 0; i < 2; i++) {
        q = BUF + (BUF[1 + (RECI(i, gBattleSetup[4 + i])->unk38F >> 1)] >> 2);
        func_80016AE0(q + (q[1] >> 2), (void *)D_800C7970[i + 2], 0);
        func_80016AE0(q + (q[2] >> 2), (void *)D_800C7970[i], 0);
    }

    func_800168F4(D_8009E2D8, BUF);
    for (i = 0; i < 2; i++) {
        q = BUF + (BUF[1 + (RECI(i, gBattleSetup[4 + i])->unk395 >> 1)] >> 2);
        n = q[0];
        func_80016AE0(q + (q[1] >> 2), (void *)D_800C7980[i], 0);
        for (p = q + 2; n >= 2; p++) {
            n--;
            func_80016AE0(q + (*p >> 2), (void *)0x801B0000, 0);
            func_8001A098((void *)0x801B0000, i, 0x13);
        }
    }

    func_800168F4(D_8009E2E4, (void *)0x801B0000);
    D_800F0518 = 0x80000001;
    D_800EDC00 &= ~0x10000;
}
