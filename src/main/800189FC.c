#include "common.h"

void File_Load(u8 *name, u8 *dst);
void Snd_Unload(s32 mask);
s16 SsVabOpenHead(u8 *data, s16 arg1);
s16 SsVabTransBody(u8 *data);
void SsVabTransCompleted(s32 arg0);
s32 printf(u8 *fmt, ...);
extern u8 D_80010B60[];
extern u8 D_80010B6C[];
extern u8 *D_80051B9C[][2];
extern u8 *D_80051E74[];
extern u8 *D_80051E84[];
extern s32 D_80051E94[];
extern s32 D_80092118[][2];
extern s32 D_80092154;
extern u8 D_80092168[];
extern u8 D_8009216C[];
extern s16 D_800922D8[];

/* US 0x800189FC */
void Snd_LoadSeBank(s32 id, s32 ch) {
    s16 r;

    if (D_80092168[ch] == 1) {
        if (D_80092118[ch][0] == 0 && D_80092118[ch][1] == id) {
            return;
        }
        Snd_Unload(1 << (ch - 1));
    }
    File_Load(D_80051B9C[id][0], D_80051E74[ch]);
    File_Load(D_80051B9C[id][1], D_80051E84[ch]);
    r = D_800922D8[ch] = SsVabOpenHead(D_80051E74[ch], D_80051E94[ch]);
    if (r < 0) {
        D_80092154 = 1;
        printf(D_80010B60, r);
        return;
    }
    if (SsVabTransBody(D_80051E84[ch]) != D_800922D8[ch]) {
        D_80092154 = 2;
        printf(D_80010B6C);
        return;
    }
    SsVabTransCompleted(1);
    D_80092168[ch] = 1;
    D_8009216C[ch] = 0;
    D_80092118[ch][0] = 0;
    D_80092118[ch][1] = id;
}
