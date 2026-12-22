#include "common.h"

typedef struct {
    u32 p : 24;
    u8 num : 8;
} GsOT_TAG;

typedef struct {
    u32 length;
    GsOT_TAG *org;
    u32 offset;
    u32 point;
    GsOT_TAG *tag;
} GsOT;

typedef struct {
    s32 tag;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u8 r;
    u8 g;
    u8 b;
} Box;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} S8A750;

typedef void (*Func)(void);

void func_8002BC78(void);
void func_8004B590(void);
void func_8002BF60(void);
void Snd_Init(void);
void func_800504E0(u8 *a, u8 *b);
void func_8004B790(s32 a);
void func_8004B7DC(void);
void func_80049AC0(void);
void func_8004E400(void);
void Gfx_InitDisplay(void);
void Gfx_InitOts(void);
void Gfx_InitView(void);
void Cd_Init(void);
void Lzss_Init(void);
void func_8004B5A0(void);
void func_80046BD4(s32 a);
u16 func_80036500(void);
void func_800363C8(u8 r, u8 g, u8 b, GsOT *ot);
void func_80046C6C(s32 a);
void func_800379E0(GsOT *ot);
void Card_Init(void);
void File_Load(void *name, void *dst);
void Lzss_Decode(u8 *src, u8 *dst, s32 a);
void Tim_LoadAt(u8 *src, s32 x, s32 y, s32 cx, s32 cy);
void func_80037F40(void *a);
void func_80037A10(s32 offset, u16 point, GsOT *ot);
void func_80037A70(GsOT *a, GsOT *b);
void Pad_SetupVibration(s32 a, u8 *b);
void Pad_Update(u8 *pad0, u8 *pad1);
void Rng_Step(void);
s32 Pad_DisconnectPause(void);
void Load_DrawNowLoading(void);
void Fade_Update(void);
void Snd_UpdatePause(void);
void Pad_SetVibration(s32 a, s32 b, s32 c);
void Snd_StopBgm(s32 a);
void Snd_StopAllVoices(s32 a);
void Snd_Unload(s32 a);
void Snd_StopXa(void);
void func_80046208(s32 a);
void func_8002BD50(s32 a);
void func_800366C0(void);
void func_80035360(Box *box, GsOT *ot, s32 pri);
void Gfx_SetScreenMode(s32 a);

extern u8 D_80010000[];
extern Func D_8005186C[];
extern u8 gBiobankLastCell;
extern Func D_8005AC3C;
extern s32 D_8005AC50[2];
extern GsOT gOt0[2];
extern GsOT gOt1[2];
extern s32 gPadPaused;
extern u16 D_8005ACAC;
extern u16 D_8005ACAE;
extern s32 gMoviePlaying;
extern u8 D_8005B2F8[];
extern s32 gSave[0x800];
extern u8 D_80086350[3];
extern s32 D_80086440;
extern s32 gSoftReset;
extern u8 gOptionSets[16];
extern s32 D_800884A4;
extern Box D_800884B0;
extern u8 gNowLoading;
extern s32 gLogoShown;
extern s32 D_800884E4;
extern Box D_800884F0;
extern u8 gSoundOptions[4];
extern s32 D_8008A738;
extern S8A750 gFade;
extern u8 D_8008A766[2];
extern s32 gFrameCount;
extern s16 gMode[2];
extern u8 gCamView[];
extern GsOT gOt2[2];
extern GsOT gOt3[2];
extern u16 D_8008A848;
extern u16 D_8008A84A;
extern s32 gPadCheckMode;
extern s32 gDmModeState;
extern u16 D_8008A95C;
extern u8 D_8008AA10[];
extern s16 D_800972FC;
extern u8 *D_80097480;

/* JP 0x80012CCC loads one image, not two, and has a shorter clear loop and
 * a shorter gOptionSets. It has no reset check in the main loop. */
#ifdef VERSION_JP
#define MAIN_LOGO_Y 0x188
#else
#define MAIN_LOGO_Y 0x120
#endif

/* US 0x80012F08: the game's main function.
 * The clear loop walks a pointer, and i also holds the offsets read from the
 * archive header: with these uses, global allocation gives the pointer v1 and
 * the counter a0, as in retail. n holds 0x800 and later 1 (s1 in retail). */
void Game_Main(void) {
    s32 i;
    s32 n;
    s32 *p;

    func_8002BC78();
    func_8004B590();
    func_8002BF60();
    Snd_Init();
    func_800504E0(D_8008AA10, D_8008AA10 + 0x22);
    func_8004B790(0);
    func_8004B7DC();
    func_80049AC0();
    func_8004E400();
    Gfx_InitDisplay();
    Gfx_InitOts();
    Gfx_InitView();
    Cd_Init();
    Lzss_Init();
    *(s32 *)gMode = 0x10000;
    gDmModeState = 0;
    gFrameCount = 0;
    gNowLoading = 0;
    gFade.unk0 = 0;
    gFade.unk4 = 0x10;
    D_800884E4 = 0;
    gFade.unk6 = 0;
    gFade.unk8 = 0x60000000;
    gFade.unkC = 0;
    gFade.unk10 = 0;
    func_8004B5A0();
    func_80046BD4(0);
    D_8008A95C = func_80036500();
    func_800363C8(D_80086350[0], D_80086350[1], D_80086350[2], &gOt0[D_8008A95C]);
    func_80046C6C(0);
#ifndef VERSION_JP
    n = 0x800;
#endif
    func_800379E0(&gOt0[D_8008A95C]);
    D_800884F0.tag = 0x50000000;
    D_800884F0.x = -0xA0;
    D_800884F0.y = -0x78;
    D_800884F0.w = 0x140;
    D_800884F0.h = 0xF0;
    D_800884F0.r = 0;
    D_800884F0.g = 0;
    D_800884F0.b = 0;
    Card_Init();
#ifdef VERSION_JP
    n = 0x6C0;
#endif
    p = gSave;
    for (i = 0; i < n; i++) {
        *p++ = 0;
    }
    D_800884A4 = -1;
    File_Load(D_80010000, (void *)0x80160000);
    /* REFACTOR(count): reuses i to lengthen its life, so global allocation
     * ranks the clear-loop pointer above i (pointer v1, i a0) */
    i = *(s32 *)0x80160004;
    Lzss_Decode(i + (u8 *)0x80160000, (u8 *)0x80120000, 0);
    Tim_LoadAt((u8 *)0x80120000, 0x3A0, MAIN_LOGO_Y, 0x380, 0x1ED);
    func_80046C6C(0);
#ifndef VERSION_JP
    /* REFACTOR(count): reuses i to lengthen its life, so global allocation
     * ranks the clear-loop pointer above i (pointer v1, i a0) */
    i = *(s32 *)0x80160008;
    Lzss_Decode(i + (u8 *)0x80160000, (u8 *)0x80120000, 0);
    Tim_LoadAt((u8 *)0x80120000, 0x380, 0x1A0, 0x390, 0x1EA);
    func_80046C6C(0);
    n = 1;
#endif
    gMoviePlaying = 0;
    gLogoShown = 0;
    D_8008A766[0] = 3;
    D_8008A766[1] = 3;
    gBiobankLastCell = 0;
#ifdef VERSION_JP
    gOptionSets[0] = 1;
    gOptionSets[1] = 2;
    gOptionSets[2] = 1;
    gOptionSets[3] = 1;
    gOptionSets[4] = 0x11;
    gOptionSets[5] = 2;
    gOptionSets[6] = 3;
    gOptionSets[7] = 1;
#else
    gOptionSets[0] = n;
    gOptionSets[1] = 2;
    gOptionSets[2] = n;
    gOptionSets[3] = n;
    gOptionSets[4] = 0;
    gOptionSets[5] = 0;
    gOptionSets[6] = 0;
    gOptionSets[7] = 0;
    gOptionSets[8] = 0x11;
    gOptionSets[9] = 2;
    gOptionSets[10] = 3;
    gOptionSets[11] = n;
    gOptionSets[12] = 0;
    gOptionSets[13] = 0;
    gOptionSets[14] = 0;
    gOptionSets[15] = 0;
    D_8008A738 = 0;
    gSoftReset = 0;
    gPadCheckMode = 0;
#endif
    while (1) {
        func_80037F40(gCamView);
        D_8008A95C = D_800972FC;
        func_80037A10(0, D_8008A84A, &gOt3[D_800972FC]);
        func_80037A10(0, D_8008A848, &gOt2[D_800972FC]);
        func_80037A10(0, D_8005ACAE, &gOt1[D_800972FC]);
        func_80037A10(0, D_8005ACAC, &gOt0[D_800972FC]);
        func_80037A70(&gOt1[D_800972FC], &gOt0[D_800972FC]);
        func_80037A70(&gOt2[D_800972FC], &gOt0[D_800972FC]);
        func_80037A70(&gOt3[D_800972FC], &gOt0[D_800972FC]);
        D_80097480 = D_8005B2F8 + D_800972FC * 0x14820;
        Pad_SetupVibration(0, D_8008AA10);
        Pad_SetupVibration(0x10, D_8008AA10 + 0x22);
        Pad_Update(D_8008AA10, D_8008AA10 + 0x22);
        D_8005AC50[0] = D_8008AA10[1] >> 4;
        D_8005AC50[1] = D_8008AA10[0x23] >> 4;
        Rng_Step();
#ifndef VERSION_JP
        gPadPaused = Pad_DisconnectPause();
#endif
        D_8005AC3C = D_8005186C[gMode[0]];
        D_8005AC3C();
        Load_DrawNowLoading();
        Fade_Update();
#ifndef VERSION_JP
        Snd_UpdatePause();
        if (gSoftReset != 0) {
            Pad_SetVibration(0, 0, 0);
            Pad_SetVibration(0, 1, 0);
            Pad_SetVibration(1, 0, 0);
            Pad_SetVibration(1, 1, 0);
            *(s32 *)gMode = 0x10000;
            gDmModeState = 0;
            gFrameCount = 0;
            gNowLoading = 1;
            Snd_StopBgm(0);
            Snd_StopAllVoices(0);
            Snd_Unload(7);
            Snd_StopXa();
            D_8008A766[0] = 3;
            D_8008A766[1] = 3;
            gBiobankLastCell = 0;
            gOptionSets[0] = 1;
            gOptionSets[1] = 2;
            gOptionSets[2] = 1;
            gOptionSets[3] = 1;
            gOptionSets[4] = 0;
            gOptionSets[5] = 0;
            gOptionSets[6] = 0;
            gOptionSets[7] = 0;
            gOptionSets[8] = 0x11;
            gOptionSets[9] = 2;
            gOptionSets[10] = 3;
            gOptionSets[11] = 1;
            gOptionSets[12] = 0;
            gOptionSets[13] = 0;
            gOptionSets[14] = 0;
            gOptionSets[15] = 0;
            gSoundOptions[0] = 0;
            gSoundOptions[1] = 0x7F;
            gSoundOptions[2] = 0x7F;
            gSoundOptions[3] = 0;
            gPadCheckMode = 0;
            D_8008A738 = 0;
            gSoftReset = 0;
        }
#endif
        func_80046208(-1);
        func_8002BD50(1);
        func_80046C6C(0);
#ifdef VERSION_JP
        gFrameCount++;
#else
        if (gPadPaused == 0) {
            gFrameCount++;
        }
#endif
        if (D_800884A4 != 0) {
            func_8002BD50(2);
        } else {
            func_8002BD50(3);
        }
        func_800366C0();
        if (D_800884A4 != 0) {
            func_800363C8(D_80086350[0], D_80086350[1], D_80086350[2], &gOt0[D_8008A95C]);
        } else {
            D_800884B0.tag = 0x60000000;
            D_800884B0.x = -0xA0;
            D_800884B0.y = -0x78;
            D_800884B0.w = 0x140;
            D_800884B0.h = 0xF0;
            D_800884B0.r = 0x40;
            D_800884B0.g = 0x40;
            D_800884B0.b = 0x40;
            func_80035360(&D_800884B0, &gOt1[D_8008A95C], 0x3FF);
        }
        func_800379E0(&gOt0[D_8008A95C]);
        Gfx_SetScreenMode(D_80086440);
    }
}
