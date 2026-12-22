#include "common.h"

typedef struct {
    s32 a;
    s32 b;
} Pair;

void SsInit(void);
void SsSetTableSize(void *p, s32 a, s32 b);
void SsSetTickMode(s32 a);
void SsStart2(void);
extern u8 D_80093708[];
extern u8 gSoundOptions[4];
extern u8 D_80092168[4];
extern u8 D_8009216C[4];
extern Pair D_80092118[4];

/* US 0x8001872C */
void Snd_Init(void) {
    s32 i;
    u8 *p;
    u8 *q;

    SsInit();
    SsSetTableSize(D_80093708, 1, 1);
    SsSetTickMode(1);
    SsStart2();
    gSoundOptions[0] = 0;
    gSoundOptions[1] = 0x7F;
    gSoundOptions[2] = 0x7F;
    gSoundOptions[3] = 0;
    i = 3;
    p = D_80092168 + i;
    while (i >= 0) {
        *p = 0;
        i--;
        p--;
    }
    i = 3;
    q = D_8009216C + i;
    while (i >= 0) {
        *q = 0;
        i--;
        q--;
    }
    for (i = 0; i < 4; i++) {
        D_80092118[i].a = -1;
        D_80092118[i].b = -1;
    }
}
