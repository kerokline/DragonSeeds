#include "common.h"

/* Functions in the US exe that are not named yet. */
void func_8001AF98(void *arg0, s32 arg1);

/* A 0x82-byte record. */
/* The field names are the US offsets. The record is 0x82 bytes on US and
 * 0x72 on JP: JP has 0x10 fewer bytes before unk6F. */
typedef struct {
#ifdef VERSION_JP
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 unk2[0x5D];
    /* 0x5F */ u8 unk6F;
    /* 0x60 */ u8 unk70[5];
    /* 0x65 */ u8 unk75;
    /* 0x66 */ u8 unk76[0xC];
#else
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 unk2[0x6D];
    /* 0x6F */ u8 unk6F;
    /* 0x70 */ u8 unk70[5];
    /* 0x75 */ u8 unk75;
    /* 0x76 */ u8 unk76[0xC];
#endif
} Unk82;

/* On JP, the array is at 0x310. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x310];
    /* 0x310 */ Unk82 unk320[18]; /* The count is a guess: 0 and 17 are used. */
#else
    /* 0x000 */ u8 unk0[0x320];
    /* 0x320 */ Unk82 unk320[18]; /* The count is a guess: 0 and 17 are used. */
#endif
} Unk84350;

extern Unk84350 D_80084350;

/* US 0x800D6D34 */
void func_800D6D34(void) {
    D_80084350.unk320[0] = D_80084350.unk320[17];
    D_80084350.unk320[0].unk6F = 100;
    D_80084350.unk320[0].unk75 = 78;
    func_8001AF98(&D_80084350.unk320[17], sizeof(Unk82));
    D_80084350.unk320[17].unk6F = 100;
    D_80084350.unk320[17].unk75 = 78;
}
