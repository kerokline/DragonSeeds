#include "common.h"
#include "exe.h"

/* One source file of the game: the main loop, the display, the fade, the
 * random numbers and the pause at a disconnected pad. The functions are in the
 * order of the source file, which is the order on JP. On US, -O3 puts the
 * small functions at the end, in the order of their first declaration: that is
 * the order of the prototypes below (docs/exe-files.md). Do not change either
 * order. */

void Game_Main(void);
void Gfx_InitDisplay(void);
void Gfx_InitOts(void);
void Gfx_InitView(void);
s32 Pad_DisconnectPause(void);
void Fade_Update(void);
s32 Rng_Range(s32 arg0);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Load_DrawNowLoading(void);
void Rng_Step(void);
void Cd_Init(void);
void Pad_SetPauseSprite(s32 tp, s32 tx, s32 ty, s32 attribute, s32 x, s32 y,
                   s32 w, s32 h, s32 u, s32 v, s32 cx, s32 cy);
void Snd_UpdatePause(void);
void Pad_OpenPauseMenu(s32 arg0);

void Card_Init(void);
void Cd_ReadFileNoToc(u8 *arg0, u8 *arg1);
void File_Load(void *name, void *dst);
void Gfx_SetScreenMode(s32 a);
s32 Host_IsPresent(void);
void Lzss_Decode(u8 *src, u8 *dst, u8 *stop);
void Lzss_Init(void);
void Pad_SetVibration(s32 a, s32 b, s32 c);
void Pad_SetupVibration(s32 a, u8 *b);
void Pad_Update(u8 *pad0, u8 *pad1);
void Snd_Init(void);
void Snd_PauseBgm(s32 a);
void Snd_ResumeBgm(s32 arg0);
void Snd_ResumeXa(void);
/* Game_Main gives it an argument, and Snd_UpdatePause gives it none. */
void Snd_StopAllVoices();
void Snd_StopXa(void);
void Snd_Unload(s32 a);
void Tim_LoadAt(u8 *src, s32 x, s32 y, s32 cx, s32 cy);

void DrawSync(s32 a);
void DsControl(s32 com, u8 *param, u8 *result);
void DsControlB(s32 com, u8 *param, u8 *result);
void DsFlush(void);
s32 DsGetToc(u8 *arg0);
void DsInit(void);
void DsSetDebug(s32 arg0);
s32 DsSystemStatus(void);
void EnterCriticalSection(void);
void ExitCriticalSection(void);
void FntFlush(s32 a);
u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
void GsClearOt(s32 offset, u16 point, GsOT *ot);
void GsDefDispBuff(u16 a, u16 b, u16 c, u16 d);
void GsDrawOt(GsOT *ot);
u16 GsGetActiveBuff(void);
void GsInit3D(void);
void GsInitGraph(u16 w, u16 h, u16 n, s32 a, s32 b);
void GsSetAmbient(s32 r, s32 g, s32 b);
void GsSetFlatLight(s32 id, GsF_LIGHT *lt);
void GsSetFogParam(GsFOGPARAM *fog);
void GsSetLightMode(s32 mode);
void GsSetOrign(s32 a, s32 b);
void GsSetProjection(s32 h);
void GsSetRefView2(GsRVIEW2 *v);
void GsSetWorkBase(void *base);
void GsSortBoxFill(GsBOXF *box, GsOT *ot, s32 pri);
void GsSortClear(u8 r, u8 g, u8 b, GsOT *ot);
void GsSortOt(GsOT *a, GsOT *b);
void GsSortSprite(GsSPRITE *sp, GsOT *ot, s32 pri);
void GsSwapDispBuff(void);
void MemCardInit(s32 a);
void MemCardStart(void);
void PadInitDirect(u8 *a, u8 *b);
void PadStartCom(void);
void ResetCallback(void);
void SetDispMask(s32 a);
void VSync(s32 a);
void __main(void);
void _bu_init(void);
void printf(u8 *arg0);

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
    PadInitDirect(gPadBuffers, gPadBuffers + 0x22);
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
    gFadeLevel = 0;
    gFade.unk6 = 0;
    gFade.unk8 = 0x60000000;
    gFade.unkC = 0;
    gFade.unk10 = 0;
    ExitCriticalSection();
    SetDispMask(0);
    gDrawBuffer = GsGetActiveBuff();
    GsSortClear(gClearColor[0], gClearColor[1], gClearColor[2], &gOt0[gDrawBuffer]);
    DrawSync(0);
#ifndef VERSION_JP
    n = 0x800;
#endif
    GsDrawOt(&gOt0[gDrawBuffer]);
    gFadeBox.attribute = 0x50000000;
    gFadeBox.x = -0xA0;
    gFadeBox.y = -0x78;
    gFadeBox.w = 0x140;
    gFadeBox.h = 0xF0;
    gFadeBox.r = 0;
    gFadeBox.g = 0;
    gFadeBox.b = 0;
    Card_Init();
#ifdef VERSION_JP
    n = 0x6C0;
#endif
    p = (s32 *)gSave;
    for (i = 0; i < n; i++) {
        *p++ = 0;
    }
    gNormalSpeed = -1;
    File_Load(gBootPicturesFile, PS1_ADDR(0x80160000));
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
    gPadPause.state = 0;
    gSoftReset = 0;
    gPadCheckMode = 0;
#endif
    while (1) {
        GsSetRefView2(&gCamView);
        gDrawBuffer = gActiveBuffer;
        GsClearOt(0, gOt3Point, &gOt3[gActiveBuffer]);
        GsClearOt(0, gOt2Point, &gOt2[gActiveBuffer]);
        GsClearOt(0, gOt1Point, &gOt1[gActiveBuffer]);
        GsClearOt(0, gOt0Point, &gOt0[gActiveBuffer]);
        GsSortOt(&gOt1[gActiveBuffer], &gOt0[gActiveBuffer]);
        GsSortOt(&gOt2[gActiveBuffer], &gOt0[gActiveBuffer]);
        GsSortOt(&gOt3[gActiveBuffer], &gOt0[gActiveBuffer]);
        GsOUT_PACKET_P = gPacketAreas[gActiveBuffer];
        Pad_SetupVibration(0, gPadBuffers);
        Pad_SetupVibration(0x10, gPadBuffers + 0x22);
        Pad_Update(gPadBuffers, gPadBuffers + 0x22);
        gPadTypes[0] = gPadBuffers[1] >> 4;
        gPadTypes[1] = gPadBuffers[0x23] >> 4;
        Rng_Step();
#ifndef VERSION_JP
        gPadPaused = Pad_DisconnectPause();
#endif
        gModeFunc = gModeFuncs[gMode.s.unk0];
        gModeFunc();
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
            gPadPause.state = 0;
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
            GsSortClear(gClearColor[0], gClearColor[1], gClearColor[2], &gOt0[gDrawBuffer]);
        } else {
            gDimBox.attribute = 0x60000000;
            gDimBox.x = -0xA0;
            gDimBox.y = -0x78;
            gDimBox.w = 0x140;
            gDimBox.h = 0xF0;
            gDimBox.r = 0x40;
            gDimBox.g = 0x40;
            gDimBox.b = 0x40;
            GsSortBoxFill(&gDimBox, &gOt1[gDrawBuffer], 0x3FF);
        }
        GsDrawOt(&gOt0[gDrawBuffer]);
        Gfx_SetScreenMode(gScreenMode);
    }
}

/* US 0x8001365C: set the draw and display offsets of the two buffers and the
 * screen size from entry 1 of the table at gScreenSizes, then set up the
 * display. Each store reads the table: an s32 local for the width gives
 * another schedule. */
void Gfx_InitDisplay(void) {
    D_8008A768 = 2;
    D_800884D4 = 0;
    gScreenMode = 1;
    gDispEnvOnly = 0;
    D_800884E0 = 0;
    D_8008A968[0] = 0;
    D_8008A978[0] = 0;
    D_8008A968[1] = 0;
    D_8008A978[1] = gScreenSizes[1].h;
    gDispX[0] = 0;
    gDispY[0] = 0;
    gDispX[1] = 0;
    gDispY[1] = gScreenSizes[1].h;
    gDrawWidths[0] = gScreenSizes[1].w;
    gDrawHeights[0] = gScreenSizes[1].h;
    gDrawWidths[1] = gScreenSizes[1].w;
    gDrawHeights[1] = gScreenSizes[1].h;
    gDispWidths[0] = gScreenSizes[1].w;
    gDispHeights[0] = gScreenSizes[1].h;
    gDispWidths[1] = gScreenSizes[1].w;
    gDispHeights[1] = gScreenSizes[1].h;
    gScreenCenterX = gDrawWidths[0] >> 1;
    gScreenCenterY = gDrawHeights[0] >> 1;
    gDisplayInterlaced = gDrawHeights[0] / 480;
    GsInitGraph(gDrawWidths[0], gDrawHeights[0], gDisplayInterlaced + 4, 0, 0);
    if (gDisplayInterlaced == 0) {
        GsDefDispBuff(gDispX[1], gDispX[1], gDispX[0], gDispY[0]);
    } else {
        GsDefDispBuff(gDispX[0], gDispX[0], gDispX[0], gDispY[0]);
    }
    GsInit3D();
    GsSetOrign(gScreenCenterX, gScreenCenterY);
    GsDRAWENV.dtd = 0;
    gClearColor[0] = 0;
    gClearColor[1] = 0;
    gClearColor[2] = 0;
    gScreenModePending = 1;
}

/* US 0x80013844 */
void Gfx_InitOts(void) {
    gOt0[0].length = 4;
    gOt0[0].org = gOt0Tags[0];
    gOt0[1].length = 4;
    gOt0[1].org = gOt0Tags[1];
    gOt1[0].length = 10;
    gOt1[0].org = gOt1Tags[0];
    gOt1[1].length = 10;
    gOt1[1].org = gOt1Tags[1];
    gOt2[0].length = 2;
    gOt2[0].org = gOt2Tags[0];
    gOt2[1].length = 2;
    gOt2[1].org = gOt2Tags[1];
    gOt3[0].length = 2;
    gOt3[0].org = gOt3Tags[0];
    gOt3[1].length = 2;
    gOt3[1].org = gOt3Tags[1];
    gOt0Point = 0;
    gOt1Point = 5;
    gOt2Point = 11;
    gOt3Point = 13;
    GsSetWorkBase(gPacketAreas[0]);
    GsClearOt(0, gOt0Point, &gOt0[0]);
    GsClearOt(0, gOt1Point, &gOt1[0]);
    GsClearOt(0, gOt2Point, &gOt2[0]);
    GsClearOt(0, gOt3Point, &gOt3[0]);
    GsSetWorkBase(gPacketAreas[1]);
    GsClearOt(0, gOt0Point, &gOt0[1]);
    GsClearOt(0, gOt1Point, &gOt1[1]);
    GsClearOt(0, gOt2Point, &gOt2[1]);
    GsClearOt(0, gOt3Point, &gOt3[1]);
}

/* US 0x800139F8 */
void Gfx_InitView(void) {
    gProjectionDistance = 1000;
    GsSetProjection(1000);
    gCamView.vpx = 0;
    gCamView.vpy = 0;
    gCamView.vpz = -0x400;
    gCamView.vrx = 0;
    gCamView.vry = 0;
    gCamView.vrz = 0;
    gCamView.rz = 0;
    gCamView.super = 0;
    GsSetRefView2(&gCamView);
    gLights[0].vx = 0;
    gLights[0].vy = 100;
    gLights[0].vz = 0;
    gLights[0].r = 0x80;
    gLights[0].g = 0x80;
    gLights[0].b = 0x80;
    GsSetFlatLight(0, &gLights[0]);
    gLights[1].vx = 0;
    gLights[1].vy = 0;
    gLights[1].vz = 100;
    gLights[1].r = 0x80;
    gLights[1].g = 0x80;
    gLights[1].b = 0x80;
    GsSetFlatLight(1, &gLights[1]);
    gLights[2].vx = 1;
    gLights[2].vy = 1;
    gLights[2].vz = 1;
    gLights[2].r = 0;
    gLights[2].g = 0;
    gLights[2].b = 0;
    GsSetFlatLight(2, &gLights[2]);
    GsSetAmbient(0x80, 0x80, 0x80);
    GsSetLightMode(0);
    gFogParam.dqa = -gProjectionDistance * 64 * 100 / gProjectionDistance;
    gFogParam.dqb = 0x01400000;
    gFogParam.bfc = 0;
    gFogParam.gfc = 0;
    gFogParam.rfc = 0;
    GsSetFogParam(&gFogParam);
}

/* US 0x80014BAC */
void Cd_Init(void) {
    s32 r;

    DsInit();
    DsSetDebug(0);
    gHostPresent = -1;
    gHostProbeFile = gHostProbePath;
    Host_IsPresent();
    gCdFileTablePtr = gCdFileTable;
    Cd_ReadFileNoToc(gCdFileTableFile, gCdFileTable);
    DsControl(1, 0, gCdStatus);
    if (gCdStatus[0] & 0x10) {
        while (DsSystemStatus() != 1) {
        }
    }
    r = DsGetToc(gCdToc);
    gCdTocResult = r;
    if (r == 0) {
        printf(gCdTocErrorDebugText);
        DsControlB(9, 0, 0);
        DsFlush();
    }
}

/* The VRAM row of the texture page and the v of the sprite. */
#ifdef VERSION_JP
#define TP_Y 0x188
#define SP_V 0x88
#else
#define TP_Y 0x120
#define SP_V 0x20
#endif

/* US 0x80014A8C */
void Load_DrawNowLoading(void) {
    GsSPRITE sp;
    u16 tp;

    if (gNowLoading != 0) {
        tp = GetTPage(0, 0, 0x380, TP_Y);
        sp.attribute = 0x40000000;
        sp.x = 0x10;
        sp.y = 0x48;
        sp.w = 0x80;
        sp.h = 0x10;
        sp.tpage = tp;
        sp.u = 0x80;
        sp.v = SP_V;
        sp.cx = 0x380;
        sp.cy = 0x1ED;
        sp.r = 0x80;
        sp.g = 0x80;
        sp.b = 0x80;
        sp.mx = 0;
        sp.my = 0;
        sp.scalex = 0x1000;
        sp.scaley = 0x1000;
        sp.rotate = 0;
        GsSortSprite(&sp, &gOt0[gActiveBuffer], 0);
    }
}

#ifndef VERSION_JP

/* US 0x80013B54 */
s32 Pad_DisconnectPause(void) {
    s32 bad[2];
    s32 ret;
    s32 anyBad;
    s32 count;
    s32 x0;
    s32 y0;
    u32 pressed;
    u32 p1;
    s32 i;
    s32 j;
    s32 t;
    s32 low;

    ret = 0;
    bad[0] = 0;
    bad[1] = 0;
    anyBad = 0;
    if (gPadCheckMode == 0) {
        goto done;
    }
    if (gNowLoading != 0) {
        goto done;
    }
    gPadPauseFrames++;
    if (gPadTypes[0] != 2 && gPadTypes[0] != 4 && gPadTypes[0] != 5 &&
        gPadTypes[0] != 7) {
        bad[0] = 1;
    }
    if (gPadCheckMode == 1 || gPadCheckMode == 5 || gPadCheckMode == 6) {
        x0 = 0x60;
        y0 = 0x50;
        count = 1;
    } else {
        x0 = 0x18;
        y0 = 0x50;
        count = 2;
        if (gPadTypes[1] != 2 && gPadTypes[1] != 4 && gPadTypes[1] != 5 &&
            gPadTypes[1] != 7) {
            bad[1] = 1;
        }

    }
    if (bad[0] == 1 || bad[1] == 1) {
        anyBad = 1;
    }
    if (bad[1] == 0 && gPadWasMissing[1] != 0) {
        if (bad[0] == 0) {
            gPadPause.padIndex = 1;
        }
    }
    if (bad[0] == 0 && gPadWasMissing[0] != 0 && bad[1] == 0) {
        gPadPause.padIndex = 0;
    }

    pressed = (gPad2Held ^ gPauseLastPad2) & gPad2Held;
    gPadPause.padIndex &= 1;
    gPauseLastPad2 = gPad2Held;
    p1 = (gPadHeld ^ gPauseLastPad) & gPadHeld;
    gPauseLastPad = gPadHeld;
    if (gPadPause.padIndex == 0) {
        pressed = p1;
    }
    gPadWasMissing[0] = bad[0];
    gPadWasMissing[1] = bad[1];

    switch (gPadPause.state) {
    case 0:
        gPadPause.cursor = 0;
        gPadPause.confirm = 1;
        gPadPause.state++;
    case 1:
        if (anyBad != 0) {
            gPadPause.state++;
        }
        break;
    case 2:
        gPadPause.state++;
    case 3:
        ret = 1;
        if (anyBad == 0) {
            gPadPause.state++;
        }
        break;
    case 4:
        gPadPause.cursor = 0;
        gPadPause.confirm = 1;
        gPadPause.state++;
    case 5:
        ret = 1;
        if (anyBad != 0) {
            gPadPause.state = 2;
        } else if (pressed & 0x5000) {
            gPadPause.cursor = (gPadPause.cursor + 1) & 1;
        } else if (pressed & 0x840) {
            if (gPadPause.cursor == 0) {
                gPadPause.state = 100;
            } else {
                gPadPause.state++;
            }
        }
        break;
    case 6:
        gPadPause.cursor = 0;
        gPadPause.confirm = 1;
        gPadPause.state++;
    case 7:
        ret = 1;
        if (anyBad != 0) {
            gPadPause.state = 2;
        } else if (pressed & 0xA000) {
            gPadPause.confirm = (gPadPause.confirm + 1) & 1;
        } else if (pressed & 0x40) {
            if (gPadPause.confirm == 0) {
                gSoftReset = ret;
                gPausedSounds = 0;
                gPadPause.state = 100;
            } else {
                gPadPause.state = 4;
            }
        }
        break;
    default:
        gPad2Pressed = 0;
        gPadPressed = 0;
        gPad2Repeat = 0;
        gPadRepeat = 0;
        gPadPause.state = 0;
        break;
    }

    if (ret != 0) {
        gPad2Held = 0;
        gPadHeld = 0;
        gPad2Pressed = 0;
        gPadPressed = 0;
        gPad2Repeat = 0;
        gPadRepeat = 0;
    }

    switch (gPadPause.state) {
    case 2:
    case 3:
        for (i = 0; i < count; i++) {
            if (bad[i] == 1) {
                Pad_SetPauseSprite(0, 0x380, 0x1A0, 0x40000000,
                              x0 + i * 0x90 + 0x48, y0 + 0x30, 0x10, 0xC,
                              i * 16 + 0xD0, 0xCC, 0x390, 0x1EA);
                GsSortSprite(&gPadPauseSprite, &gOt0[gActiveBuffer], 0);
                Pad_SetPauseSprite(0, 0x380, 0x1A0, 0x40000000, x0 + i * 0x90,
                              y0, 0x80, 0x40, 0, 0xA0, 0x390, 0x1EA);
                GsSortSprite(&gPadPauseSprite, &gOt0[gActiveBuffer], 0);
            }
        }
        break;
    case 4:
    case 5:
        Pad_SetPauseSprite(0, 0x380, 0x1A0, 0x40000000, 0x70, 0x54, 0x10, 0xC,
                      gPadPause.padIndex * 16 + 0xD0, 0xCC, 0x390, 0x1EA);
        GsSortSprite(&gPadPauseSprite, &gOt0[gActiveBuffer], 0);
        Pad_SetPauseSprite(0, 0x380, 0x1A0, 0x40000000, 0x80, 0x54, 0x10, 0xC,
                      0xF0, 0xCC, 0x390, 0x1EA);
        GsSortSprite(&gPadPauseSprite, &gOt0[gActiveBuffer], 0);
        Pad_SetPauseSprite(0, 0x380, 0x1A0, 0x40000000, 0x90, 0x54, 0x30, 0xC,
                      0x80, 0xB4, 0x390, 0x1EA);
        GsSortSprite(&gPadPauseSprite, &gOt0[gActiveBuffer], 0);
        Pad_SetPauseSprite(0, 0x380, 0x1A0, 0x40000000, 0x60, 0x50, 0x80, 0x14,
                      0x80, 0xA0, 0x390, 0x1EA);
        GsSortSprite(&gPadPauseSprite, &gOt0[gActiveBuffer], 0);
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                Pad_SetPauseSprite(0, 0x380, 0x1A0, 0x40000000,
                              gPauseItemRects[i * 2 + j].x, gPauseItemRects[i * 2 + j].y,
                              gPauseItemRects[i * 2 + j].w, gPauseItemRects[i * 2 + j].h,
                              gPauseItemRects[i * 2 + j].u, gPauseItemRects[i * 2 + j].v,
                              0x390, 0x1EA);
                if (i == gPadPause.cursor) {
                    s32 d;
                    t = gPadPauseFrames << 3;
                    low = t & 0xFF;
                    if (t & 0x80) {
                        d = 0x11F - low;
                    } else {
                        d = low + 0x20;
                    }
                    gPadPauseSprite.b = d;
                    gPadPauseSprite.g = d;
                    gPadPauseSprite.r = d;
                } else {
                    gPadPauseSprite.b = 0x40;
                    gPadPauseSprite.g = 0x40;
                    gPadPauseSprite.r = 0x40;
                }
                GsSortSprite(&gPadPauseSprite, &gOt0[gActiveBuffer], 0);
            }
        }
        break;
    case 6:
    case 7:
        Pad_SetPauseSprite(0, 0x380, 0x1A0, 0x40000000, 0x70, 0x54, 0x10, 0xC,
                      gPadPause.padIndex * 16 + 0xD0, 0xCC, 0x390, 0x1EA);
        GsSortSprite(&gPadPauseSprite, &gOt0[gActiveBuffer], 0);
        Pad_SetPauseSprite(0, 0x380, 0x1A0, 0x40000000, 0x80, 0x54, 0x10, 0xC,
                      0xF0, 0xCC, 0x390, 0x1EA);
        GsSortSprite(&gPadPauseSprite, &gOt0[gActiveBuffer], 0);
        Pad_SetPauseSprite(0, 0x380, 0x1A0, 0x40000000, 0x90, 0x54, 0x30, 0xC,
                      0x80, 0xB4, 0x390, 0x1EA);
        GsSortSprite(&gPadPauseSprite, &gOt0[gActiveBuffer], 0);
        Pad_SetPauseSprite(0, 0x380, 0x1A0, 0x40000000, 0x78, 0x68, 0x50, 0xC, 0x80,
                      0xCC, 0x390, 0x1EA);
        GsSortSprite(&gPadPauseSprite, &gOt0[gActiveBuffer], 0);
        for (i = 0, y0 = 0x50; i < 2; i++) {
            Pad_SetPauseSprite(0, 0x380, 0x1A0, 0x40000000, 0x60, y0, 0x80, 0x14,
                          0x80, 0xA0, 0x390, 0x1EA);
            GsSortSprite(&gPadPauseSprite, &gOt0[gActiveBuffer], 0);
            y0 += 0x14;
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                Pad_SetPauseSprite(0, 0x380, 0x1A0, 0x40000000,
                              gPauseConfirmRects[i * 3 + j].x, gPauseConfirmRects[i * 3 + j].y,
                              gPauseConfirmRects[i * 3 + j].w, gPauseConfirmRects[i * 3 + j].h,
                              gPauseConfirmRects[i * 3 + j].u, gPauseConfirmRects[i * 3 + j].v,
                              0x390, 0x1EA);
                if (i == gPadPause.confirm) {
                    s32 d;
                    t = gPadPauseFrames << 3;
                    low = t & 0xFF;
                    if (t & 0x80) {
                        d = 0x11F - low;
                    } else {
                        d = low + 0x20;
                    }
                    gPadPauseSprite.b = d;
                    gPadPauseSprite.g = d;
                    gPadPauseSprite.r = d;
                } else {
                    gPadPauseSprite.b = 0x40;
                    gPadPauseSprite.g = 0x40;
                    gPadPauseSprite.r = 0x40;
                }
                GsSortSprite(&gPadPauseSprite, &gOt0[gActiveBuffer], 0);
            }
        }
        break;
    }
done:
    return ret;
}

#endif

/* US 0x80014790: step the screen fade. The case 1 test of unk6 jumps past
 * the D_8008A756 test after the switch: retail does this jump, and GCC
 * does not find it from an if/else. */
void Fade_Update(void) {
    GsBOXF *p = &gFadeBox;
    FadeState *f = &gFade;

    if (f->unk2 != 0) {
        gFadeLevel = (u8)gFadeLevel;
        gFadeBox.attribute = f->unk8;
        f->unk6 = 1;
        f->unk2 = 0;
        f->unk10 = 1;
    }
    switch (f->unk10) {
    case 0:
        break;
    case 1:
        if (f->unk6 == 0) {
            goto chk;
        }
        if (gFade.unk0 == 0) {
            gNowLoading = 0;
#ifndef VERSION_JP /* JP does not test gPadPaused. */
            if (gPadPaused == 0)
#endif
            {
                gFadeLevel -= f->unk4;
            }
            if (gFadeLevel <= 0) {
                f->unk10 = 2;
                gFadeLevel = 0;
            }
        } else {
#ifndef VERSION_JP /* JP does not test gPadPaused. */
            if (gPadPaused == 0)
#endif
            {
                gFadeLevel += f->unk4;
            }
            if (gFadeLevel >= 0xFF) {
                f->unk10 = 2;
                gFadeLevel = 0xFF;
            }
        }
        break;
    case 2:
        f->unk6 = 0;
        f->unk10 = 0;
        D_8008A760 = 0;
        break;
    default:
        D_8008A760 = 0;
        break;
    }
    if (D_8008A756 == 0) {
    chk:
        if (gFade.unk0 == 0) {
            return;
        }
    }
    p->r = gFadeLevel;
    p->g = gFadeLevel;
    p->b = gFadeLevel;
    switch (D_8008A75C) {
    case 0:
        GsSortBoxFill(p, &gOt0[gDrawBuffer], 0);
        break;
    case 1:
        GsSortBoxFill(p, &gOt1[gDrawBuffer], 0);
        break;
    case 2:
        GsSortBoxFill(p, &gOt2[gDrawBuffer], 0);
        break;
    case 3:
        GsSortBoxFill(p, &gOt3[gDrawBuffer], 0);
        break;
    }
}

/* US 0x80014A68 */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    /* REFACTOR(view): one store sets unk0 and unk2. */
    *(s32 *)&gFade.unk0 = arg0;
    gFade.unk4 = arg1;
    gFade.unk8 = arg2;
    gFade.unkC = arg3;
    gFade.unk6 = 1;
}

/* US 0x80014B58 */
void Rng_Step(void) {
    u32 x, y;

    gRngSeed += gPadHeld;
    gRngSeed = gRngSeed + gPadPressed + 0x33333333;
    x = gRngSeed + gFrameCount;
    y = x << 16;
    gRngSeed = (x >> 16) | y;
}

/* US 0x800149F4 */
s32 Rng_Range(s32 arg0) {
    u32 r;
    u32 x, y;

    if (arg0 <= 0) {
        return 0;
    }
    r = gRngSeed % arg0;
    gRngSeed += gPadHeld;
    gRngSeed = gRngSeed + gPadPressed + 0x33333333;
    x = gRngSeed + gFrameCount * 3;
    y = x << 16;
    gRngSeed = (x >> 16) | y;
    return r;
}

#ifndef VERSION_JP

/* US 0x80014C84 */
void Pad_SetPauseSprite(s32 tp, s32 tx, s32 ty, s32 attribute, s32 x, s32 y,
                   s32 w, s32 h, s32 u, s32 v, s32 cx, s32 cy) {
    u16 t;

    t = GetTPage(tp, 0, tx, ty);
    gPadPauseSprite.attribute = attribute;
    gPadPauseSprite.tpage = t;
    gPadPauseSprite.r = 0x80;
    gPadPauseSprite.g = 0x80;
    gPadPauseSprite.b = 0x80;
    gPadPauseSprite.mx = 0;
    gPadPauseSprite.my = 0;
    gPadPauseSprite.scalex = 0x1000;
    gPadPauseSprite.scaley = 0x1000;
    gPadPauseSprite.rotate = 0;
    gPadPauseSprite.x = x - 0xA0;
    gPadPauseSprite.y = y - 0x78;
    gPadPauseSprite.w = w;
    gPadPauseSprite.h = h;
    gPadPauseSprite.u = u;
    gPadPauseSprite.v = v;
    gPadPauseSprite.cx = cx;
    gPadPauseSprite.cy = cy;
}

/* US 0x80014D7C */
void Snd_UpdatePause(void) {
    if (gPadPaused != gPadWasPaused) {
        if (gPadPaused == 0) {
            printf(gPauseEndDebugText);
            gPausedSounds &= 3;
            if (gPausedSounds & 1) {
                Snd_ResumeXa();
            }
            if (gPausedSounds & 2) {
                Snd_ResumeBgm(0);
            }
            gPausedSounds = 0;
        } else {
            gPausedSounds = gSndActive;
            printf(gPauseStartDebugText);
            Snd_StopXa();
            Snd_PauseBgm(0);
            Snd_StopAllVoices();
        }
    }
    gPadWasPaused = gPadPaused;
}

/* US 0x80014E48 */
void Pad_OpenPauseMenu(s32 arg0) {
    gPadPause.confirm = 1;
    gPadPause.cursor = 0;
    gPadPause.state = 4;
    gPadPause.padIndex = arg0;
}

#endif
