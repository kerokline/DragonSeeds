#include "common.h"

#ifdef VERSION_JP
/* A dragon record: 0x72 bytes on JP (names of 6 glyphs). The JP save block
   has 0xD80 bytes. */
#define REC_CUT 0x10
#define REC_FIRST 0x310
#define SAVE_SIZE 0xD80
#define SAVE_RECS 23
#else
/* A dragon record: 0x82 bytes. */
#define REC_CUT 0
#define REC_FIRST 0x320
#define SAVE_SIZE 0x1000
#define SAVE_RECS 25
#endif

typedef struct {
    u8 pad0[0x6F - REC_CUT];
    u8 unk6F;
    u8 pad70[5];
    u8 unk75;
    u8 pad76[6];
    s16 unk7C;
    s16 unk7E;
    u8 pad80[2];
} Rec;

/* The save block of a player. The number of records is not known.
   SAVE_RECS is the most that fits. */
typedef struct {
    u8 pad0[REC_FIRST];
    Rec unk320[SAVE_RECS];
    u8 padFD2[SAVE_SIZE - REC_FIRST - SAVE_RECS * sizeof(Rec)];
} Save;

typedef struct {
    s16 unk0[3];
    u8 unk6;
    u8 unk7;
    s16 unk8[2];
} Setup;

void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800168F4(void *arg0, void *arg1);
void func_80016AE0(void *arg0, void *arg1, s32 arg2);
void func_800189FC(s32 arg0, s32 arg1);
void func_80018BBC(s32 arg0);
void func_8001A098(void *arg0, s32 arg1, s32 arg2);

extern Setup gBattleSetup;
extern Save gSave[];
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
    u32 *p;
    u32 *q;
    u32 *base;
    u32 *block;
    s32 n;
    s32 i;

    Fade_Start(0x10001, 0x7F, 0x60000000, 0);
    func_80018BBC(7);
    func_800189FC(2, 1);
    n = gSave[0].unk320[gBattleSetup.unk8[0]].unk7C;
    if (n >= 10) {
        n -= 10;
    }
    func_800189FC(D_800C7988[n][gSave[0].unk320[gBattleSetup.unk8[0]].unk7E], 2);
    n = gSave[1].unk320[gBattleSetup.unk8[1]].unk7C;
    if (n >= 10) {
        n -= 10;
    }
    func_800189FC(D_800C7988[n][gSave[1].unk320[gBattleSetup.unk8[1]].unk7E], 3);

    func_800168F4(D_8009E2B0, BUF);
    p = BUF;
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
    while (n > 0) {
        p++;
        func_80016AE0((u8 *)BUF + *p, (void *)0x80160000, 0);
        func_8001A098((void *)0x80160000, 0, 0x13);
        n--;
    }

    D_800FB9E0 = gBattleSetup.unk6;
    func_800168F4(D_800C7EB0[D_800FB9E0], BUF);
    p = BUF;
    n = *p;
    while (n > 0) {
        p++;
        func_80016AE0((u8 *)BUF + *p, (void *)0x80160000, 0);
        func_8001A098((void *)0x80160000, 0, 0x13);
        n--;
    }

    func_800168F4((void *)D_800C7B40[gSave[0].unk320[gBattleSetup.unk8[0]].unk7C]
                                    [gSave[0].unk320[gBattleSetup.unk8[0]].unk7E], BUF);
    p = BUF;
    n = *p;
    p++;
    func_80016AE0((u8 *)BUF + *p, (void *)0x80110000, 0);
    p++;
    func_80016AE0((u8 *)BUF + *p, (void *)0x8011EFA0, 0);
    p++;
    func_80016AE0((u8 *)BUF + *p, (void *)0x801A2000, 0);
    while (n >= 4) {
        p++;
        func_80016AE0((u8 *)BUF + *p, (void *)0x801B0000, 0);
        func_8001A098((void *)0x801B0000, 0, 0x13);
        n--;
    }

    func_800168F4((void *)D_800C7B40[gSave[1].unk320[gBattleSetup.unk8[1]].unk7C]
                                    [gSave[1].unk320[gBattleSetup.unk8[1]].unk7E], BUF);
    p = BUF;
    n = *p;
    p++;
    func_80016AE0((u8 *)BUF + *p, (void *)0x80158DA0, 0);
    p++;
    func_80016AE0((u8 *)BUF + *p, (void *)0x80167D40, 0);
    p++;
    while (n >= 4) {
        p++;
        func_80016AE0((u8 *)BUF + *p, (void *)0x801B0000, 0);
        func_8001A098((void *)0x801B0000, 1, 0x13);
        n--;
    }

    func_800168F4(D_8009E2CC, BUF);
    for (i = 0; i < 2; i++) {
        p = BUF;
        n = *p; /* the count, not used; JP needs the read */
        p++;
        p += gSave[i].unk320[gBattleSetup.unk8[i]].unk6F >> 1;
        q = BUF + (*p >> 2);
        p = q;
        q++;
        func_80016AE0(p + (*q >> 2), (void *)D_800C7970[i + 2], 0);
        q++;
        func_80016AE0(p + (*q >> 2), (void *)D_800C7970[i], 0);
    }

    func_800168F4(D_8009E2D8, BUF);
    for (i = 0; i < 2; i++) {
        p = BUF + 1;
        p += gSave[i].unk320[gBattleSetup.unk8[i]].unk75 >> 1;
        block = BUF + (*p >> 2);
        n = *block;
        q = block + 1;
        base = block;
        func_80016AE0(base + (*q >> 2), (void *)D_800C7980[i], 0);
        while (n >= 2) {
            q++;
            func_80016AE0(base + (*q >> 2), (void *)0x801B0000, 0);
            func_8001A098((void *)0x801B0000, i, 0x13);
            n--;
        }
    }

    func_800168F4(D_8009E2E4, (void *)0x801B0000);
    D_800F0518 = 0x80000001;
    D_800EDC00 &= ~0x10000;
}
