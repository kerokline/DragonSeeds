#include "common.h"
#include "exe.h"

typedef void (*Func)(void);

void __main(void);
void EnterCriticalSection(void);
void ResetCallback(void);
void Snd_Init(void);
void PadInitDirect(u8 *a, u8 *b);
void MemCardInit(s32 a);
void MemCardStart(void);
void _bu_init(void);
void PadStartCom(void);
void Gfx_InitDisplay(void);
void Gfx_InitOts(void);
void Gfx_InitView(void);
void Cd_Init(void);
void Lzss_Init(void);
void ExitCriticalSection(void);
void SetDispMask(s32 a);
u16 GsGetActiveBuff(void);
void GsSortClear(u8 r, u8 g, u8 b, GsOT *ot);
void DrawSync(s32 a);
void GsDrawOt(GsOT *ot);
void Card_Init(void);
void File_Load(void *name, void *dst);
void Lzss_Decode(u8 *src, u8 *dst, u8 *stop);
void Tim_LoadAt(u8 *src, s32 x, s32 y, s32 cx, s32 cy);
void GsSetRefView2(void *a);
void GsClearOt(s32 offset, u16 point, GsOT *ot);
void GsSortOt(GsOT *a, GsOT *b);
void Pad_SetupVibration(s32 a, u8 *b);
void Pad_Update(u8 *pad0, u8 *pad1);
void Rng_Step(void);
s32 Pad_DisconnectPause(void);
void Load_DrawNowLoading(void);
void Fade_Update(void);
void Snd_UpdatePause(void);
void Pad_SetVibration(s32 a, s32 b, s32 c);
void Snd_PauseBgm(s32 a);
void Snd_StopAllVoices(s32 a);
void Snd_Unload(s32 a);
void Snd_StopXa(void);
void FntFlush(s32 a);
void VSync(s32 a);
void GsSwapDispBuff(void);
void GsSortBoxFill(GsBOXF *box, GsOT *ot, s32 pri);
void Gfx_SetScreenMode(s32 a);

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

    __main();
    EnterCriticalSection();
    ResetCallback();
    Snd_Init();
    PadInitDirect(D_8008AA10, D_8008AA10 + 0x22);
    MemCardInit(0);
    MemCardStart();
    _bu_init();
    PadStartCom();
    Gfx_InitDisplay();
    Gfx_InitOts();
    Gfx_InitView();
    Cd_Init();
    Lzss_Init();
    gMode.w = 0x10000;
    gDmModeState.w = 0;
    gFrameCount = 0;
    gNowLoading = 0;
    /* REFACTOR(view): one store clears unk0 and unk2. */
    *(s32 *)&gFade.unk0 = 0;
    gFade.unk4 = 0x10;
    D_800884E4 = 0;
    gFade.unk6 = 0;
    gFade.unk8 = 0x60000000;
    gFade.unkC = 0;
    gFade.unk10 = 0;
    ExitCriticalSection();
    SetDispMask(0);
    D_8008A95C = GsGetActiveBuff();
    GsSortClear(D_80086350[0], D_80086350[1], D_80086350[2], &gOt0[D_8008A95C]);
    DrawSync(0);
#ifndef VERSION_JP
    n = 0x800;
#endif
    GsDrawOt(&gOt0[D_8008A95C]);
    D_800884F0.attribute = 0x50000000;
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
    p = (s32 *)gSave;
    for (i = 0; i < n; i++) {
        *p++ = 0;
    }
    gNormalSpeed = -1;
    File_Load(D_80010000, PS1_ADDR(0x80160000));
    /* REFACTOR(count): reuses i to lengthen its life, so global allocation
     * ranks the clear-loop pointer above i (pointer v1, i a0) */
    i = *(s32 *)PS1_ADDR(0x80160004);
    Lzss_Decode(i + (u8 *)PS1_ADDR(0x80160000), PS1_ADDR(0x80120000), 0);
    Tim_LoadAt(PS1_ADDR(0x80120000), 0x3A0, MAIN_LOGO_Y, 0x380, 0x1ED);
    DrawSync(0);
#ifndef VERSION_JP
    /* REFACTOR(count): reuses i to lengthen its life, so global allocation
     * ranks the clear-loop pointer above i (pointer v1, i a0) */
    i = *(s32 *)PS1_ADDR(0x80160008);
    Lzss_Decode(i + (u8 *)PS1_ADDR(0x80160000), PS1_ADDR(0x80120000), 0);
    Tim_LoadAt(PS1_ADDR(0x80120000), 0x380, 0x1A0, 0x390, 0x1EA);
    DrawSync(0);
    n = 1;
#endif
    gMoviePlaying = 0;
    gLogoShown = 0;
    gShopStockAge[0] = 3;
    gShopStockAge[1] = 3;
    gBiobankLastCell = 0;
#ifdef VERSION_JP
    gOptionSets[0].unk0[0] = 1;
    gOptionSets[0].unk0[1] = 2;
    gOptionSets[0].unk0[2] = 1;
    gOptionSets[0].unk0[3] = 1;
    gOptionSets[1].unk0[0] = 0x11;
    gOptionSets[1].unk0[1] = 2;
    gOptionSets[1].unk0[2] = 3;
    gOptionSets[1].unk0[3] = 1;
#else
    gOptionSets[0].unk0[0] = n;
    gOptionSets[0].unk0[1] = 2;
    gOptionSets[0].unk0[2] = n;
    gOptionSets[0].unk0[3] = n;
    gOptionSets[0].unk4[0] = 0;
    gOptionSets[0].unk4[1] = 0;
    gOptionSets[0].unk4[2] = 0;
    gOptionSets[0].unk4[3] = 0;
    gOptionSets[1].unk0[0] = 0x11;
    gOptionSets[1].unk0[1] = 2;
    gOptionSets[1].unk0[2] = 3;
    gOptionSets[1].unk0[3] = n;
    gOptionSets[1].unk4[0] = 0;
    gOptionSets[1].unk4[1] = 0;
    gOptionSets[1].unk4[2] = 0;
    gOptionSets[1].unk4[3] = 0;
    D_8008A738.state = 0;
    gSoftReset = 0;
    gPadCheckMode = 0;
#endif
    while (1) {
        GsSetRefView2(&gCamView);
        D_8008A95C = gActiveBuffer;
        GsClearOt(0, D_8008A84A, &gOt3[gActiveBuffer]);
        GsClearOt(0, gOt2Point, &gOt2[gActiveBuffer]);
        GsClearOt(0, D_8005ACAE, &gOt1[gActiveBuffer]);
        GsClearOt(0, D_8005ACAC, &gOt0[gActiveBuffer]);
        GsSortOt(&gOt1[gActiveBuffer], &gOt0[gActiveBuffer]);
        GsSortOt(&gOt2[gActiveBuffer], &gOt0[gActiveBuffer]);
        GsSortOt(&gOt3[gActiveBuffer], &gOt0[gActiveBuffer]);
        D_80097480 = D_8005B2F8[gActiveBuffer];
        Pad_SetupVibration(0, D_8008AA10);
        Pad_SetupVibration(0x10, D_8008AA10 + 0x22);
        Pad_Update(D_8008AA10, D_8008AA10 + 0x22);
        D_8005AC50[0] = D_8008AA10[1] >> 4;
        D_8005AC50[1] = D_8008AA10[0x23] >> 4;
        Rng_Step();
#ifndef VERSION_JP
        gPadPaused = Pad_DisconnectPause();
#endif
        D_8005AC3C = D_8005186C[gMode.s.unk0];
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
            gMode.w = 0x10000;
            gDmModeState.w = 0;
            gFrameCount = 0;
            gNowLoading = 1;
            Snd_PauseBgm(0);
            Snd_StopAllVoices(0);
            Snd_Unload(7);
            Snd_StopXa();
            gShopStockAge[0] = 3;
            gShopStockAge[1] = 3;
            gBiobankLastCell = 0;
            gOptionSets[0].unk0[0] = 1;
            gOptionSets[0].unk0[1] = 2;
            gOptionSets[0].unk0[2] = 1;
            gOptionSets[0].unk0[3] = 1;
            gOptionSets[0].unk4[0] = 0;
            gOptionSets[0].unk4[1] = 0;
            gOptionSets[0].unk4[2] = 0;
            gOptionSets[0].unk4[3] = 0;
            gOptionSets[1].unk0[0] = 0x11;
            gOptionSets[1].unk0[1] = 2;
            gOptionSets[1].unk0[2] = 3;
            gOptionSets[1].unk0[3] = 1;
            gOptionSets[1].unk4[0] = 0;
            gOptionSets[1].unk4[1] = 0;
            gOptionSets[1].unk4[2] = 0;
            gOptionSets[1].unk4[3] = 0;
            gSoundOptions.unk0[0] = 0;
            gSoundOptions.unk0[1] = 0x7F;
            gSoundOptions.unk0[2] = 0x7F;
            gSoundOptions.unk0[3] = 0;
            gPadCheckMode = 0;
            D_8008A738.state = 0;
            gSoftReset = 0;
        }
#endif
        FntFlush(-1);
        VSync(1);
        DrawSync(0);
#ifdef VERSION_JP
        gFrameCount++;
#else
        if (gPadPaused == 0) {
            gFrameCount++;
        }
#endif
        if (gNormalSpeed != 0) {
            VSync(2);
        } else {
            VSync(3);
        }
        GsSwapDispBuff();
        if (gNormalSpeed != 0) {
            GsSortClear(D_80086350[0], D_80086350[1], D_80086350[2], &gOt0[D_8008A95C]);
        } else {
            D_800884B0.attribute = 0x60000000;
            D_800884B0.x = -0xA0;
            D_800884B0.y = -0x78;
            D_800884B0.w = 0x140;
            D_800884B0.h = 0xF0;
            D_800884B0.r = 0x40;
            D_800884B0.g = 0x40;
            D_800884B0.b = 0x40;
            GsSortBoxFill(&D_800884B0, &gOt1[D_8008A95C], 0x3FF);
        }
        GsDrawOt(&gOt0[D_8008A95C]);
        Gfx_SetScreenMode(D_80086440);
    }
}
