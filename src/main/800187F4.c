#include "common.h"

typedef struct {
    s32 a;
    s32 b;
} Pair;

typedef struct {
    u8 pad0[6];
    s16 vab;
} SoundState;

s32 printf(char *fmt, ...);
void Snd_Unload(s32 arg);
void File_Load(s32 file, u8 *dst);
void Lzss_Decode(u8 *src, u8 *dst, s32 arg2);
s16 SsVabOpenHead(u8 *head, s32 id);
s16 SsVabTransBody(u8 *body);
void SsVabTransCompleted(s32 arg);
s16 SsSeqOpen(u8 *seq, s16 vab);
void SsSeqSetVol(s16 seq, s32 l, s32 r);
extern char D_80010B2C[];
extern char D_80010B38[];
extern char D_80010B40[];
extern char D_80010B50[];
extern u8 D_80092168[4];
extern u8 D_8009216C[4];
extern Pair D_80092118[4];
extern s32 D_80051D34[];
extern s32 D_80160004;
extern s32 D_80160008;
extern s32 D_8016000C;
extern SoundState D_800922D8;
extern s16 D_800922EE;
extern s32 D_80092154;
extern u8 gSoundOptions[];
extern s32 gSndActive;

/* US 0x800187F4 */
void Snd_LoadBgm(s32 idx) {
    s32 n = idx;
    /* REFACTOR(count): this first value is never read. The set before
     * the third load makes base live from the top, so cse keeps base as
     * the head of its constant and does not replace it with the copy of
     * the first two loads. base then dies in a0 (move a0,s0). */
    u8 *base = (u8 *)0x80160000;
    s32 off;

    if (D_80092168[3] == 1 && D_80092118[3].a == 1 && D_80092118[3].b == idx) {
        printf(D_80010B2C);
        return;
    }
    printf(D_80010B38);
    if (D_80092168[3] == 1) {
        Snd_Unload(4);
    }
    File_Load(D_80051D34[n], (u8 *)0x80160000);
    /* REFACTOR(count): one variable for the three header words. It is
     * set three times, so it is not local, and it does not get the a0
     * hint of the sum (retail word in v0) */
    off = D_80160004;
    Lzss_Decode((u8 *)0x80160000 + off, (u8 *)0x801F8000, 0);
    off = D_80160008;
    Lzss_Decode((u8 *)0x80160000 + off, (u8 *)0x80120000, 0);
    base = (u8 *)0x80160000;
    off = D_8016000C;
    Lzss_Decode((u8 *)(off + (s32)base), (u8 *)0x801FC000, 0);
    D_800922D8.vab = SsVabOpenHead((u8 *)0x801F8000, 3);
    if (D_800922D8.vab < 0) {
        D_80092154 = 1;
        printf(D_80010B40, D_800922D8.vab);
        return;
    }
    if (SsVabTransBody((u8 *)0x80120000) != D_800922D8.vab) {
        D_80092154 = 2;
        printf(D_80010B50);
        return;
    }
    SsVabTransCompleted(1);
    D_800922EE = SsSeqOpen((u8 *)0x801FC000, D_800922D8.vab);
    SsSeqSetVol(D_800922EE, gSoundOptions[1], gSoundOptions[1]);
    D_80092168[3] = 1;
    D_8009216C[3] = 1;
    D_80092118[3].a = 1;
    D_80092118[3].b = idx;
#ifndef VERSION_JP
    /* JP does not have this statement (logic) */
    gSndActive &= 1;
#endif
}
