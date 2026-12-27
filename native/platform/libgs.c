/*
 * LIBGS: the start, the frame buffers, the ordering tables, the camera, the lights
 * and the TIM pictures.
 *
 * The behavior was read from the library code of the US exe. The JP code of these
 * objects is the same. tools/native/picture_record.lua records the results of the
 * library, and picture_test.c compares them. The sprites are in libgs_2d.c, and
 * the models are in libgs_3d.c.
 */
#include <stdio.h>
#include <string.h>

#include "gs_state.h"
#include "libgpu.h"
#include "libgte.h"
#include "platform.h"
#include "ps1_addr.h"

/* The parameters of the frame buffers have 16 bits. The caller extends some of them
   with zeros, so each function takes the low 16 bits. */
void Psx_GsInitGraph(int width, int height, int flags, int dither, int rgb24);
void Psx_GsInitGraph2(int width, int height, int flags, int dither, int rgb24);
void Psx_GsInit3D(void);
void Psx_GsDefDispBuff(int x0, int y0, int x1, int y1);
void Psx_GsDefDispBuff2(int x0, int y0, int x1, int y1);
void Psx_GsSetOrign(int x, int y);
int Psx_GsGetActiveBuff(void);
void Psx_GsSwapDispBuff(void);
void Psx_GsSetWorkBase(u8 *base);
void Psx_GsClearOt(int offset, int point, GsOT *table);
void Psx_GsDrawOt(GsOT *table);
GsOT *Psx_GsSortOt(GsOT *from, GsOT *to);
void Psx_GsSortClear(int r, int g, int b, GsOT *table);
void Psx_GsSetProjection(int distance);
void Psx_GsSetLightMode(int mode);
void Psx_GsSetFogParam(GsFOGPARAM *fog);
void Psx_GsSetAmbient(int r, int g, int b);
int Psx_GsSetFlatLight(int id, GsF_LIGHT *light);
int Psx_GsSetRefView2(GsRVIEW2 *view);
void Psx_GsGetTimInfo(u32 *tim, GsIMAGE *image);

GsState gGs;
static void (*sSwapListener)(void);
static void (*sBeforeDraw)(void);
static void (*sAfterDraw)(const GsOT *table);

/* VALUE * 4096. The PS1 drops the bits above 32. */
static int Fixed(int value)
{
    return (int)((unsigned int)value << 12);
}

/* The length of (X, Y, Z), with the same loss of bits. */
static int Length(int x, int y, int z)
{
    unsigned int sum = (unsigned int)x * (unsigned int)x + (unsigned int)y * (unsigned int)y +
                       (unsigned int)z * (unsigned int)z;

    return Psx_SquareRoot0((int)sum);
}

/* ---- The frame buffers ---- */

/* GsSetDrawBuffClip: put the clip area in the active buffer. */
static void SetClip(void)
{
    GsDRAWENV.clip.x = (s16)(gGs.clip.x + PSDBASEX[gActiveBuffer]);
    GsDRAWENV.clip.y = (s16)(gGs.clip.y + PSDBASEY[gActiveBuffer]);
    GsDRAWENV.clip.w = gGs.clip.w;
    GsDRAWENV.clip.h = gGs.clip.h;
    LibGpu_PutDrawEnv(&GsDRAWENV);
}

/* GsSetDrawBuffOffset: put the center of the picture in the active buffer. The GPU
   or the GTE adds this offset to each point. */
static void SetOffset(void)
{
    if (gGs.offsetInGpu != 0) {
        gGs.position[0] = 0;
        gGs.position[1] = 0;
        GsDRAWENV.ofs[0] = (s16)(gGs.origin[0] + PSDBASEX[gActiveBuffer]);
        GsDRAWENV.ofs[1] = (s16)(gGs.origin[1] + PSDBASEY[gActiveBuffer]);
        LibGpu_PutDrawEnv(&GsDRAWENV);
    } else {
        /* The library uses the buffer that is not active in this mode. */
        int buffer = gActiveBuffer == 0;

        gGs.position[0] = (s16)(gGs.origin[0] + PSDBASEX[buffer]);
        gGs.position[1] = (s16)(gGs.origin[1] + PSDBASEY[buffer]);
        Gte_SetOffset(gGs.position[0], gGs.position[1]);
    }
}

/* The part of the start that GsInitGraph and GsInitGraph2 share. */
static void StartPicture(int width, int height)
{
    int i;

    if (width == 0) {
        Platform_Stop("The game started a picture with the width 0.");
    }
    gGs.width = width;
    gGs.height = height;
    memset(&gGs.identity, 0, sizeof(gGs.identity));
    for (i = 0; i < 3; i++) {
        gGs.identity.m[i][i] = 0x1000;
    }
    gGs.aspect = gGs.identity;
    gGs.aspect.m[1][1] = (s16)((height << 14) / width / 3);
    memset(&gGs.lightDirection, 0, sizeof(gGs.lightDirection));
    memset(&gGs.lightColor, 0, sizeof(gGs.lightColor));
    memset(gGs.packetX, 0, sizeof(gGs.packetX));
    memset(gGs.packetY, 0, sizeof(gGs.packetY));
    gGs.origin[0] = 0;
    gGs.origin[1] = 0;
    for (i = 0; i < 2; i++) {
        gGs.clear[i].tag = 3u << 24;
        gGs.clear[i].code = 2;
    }
    gGs.frameCount = 1;
    gGs.clip.x = 0;
    gGs.clip.y = 0;
    gGs.clip.w = (s16)width;
    gGs.clip.h = (s16)height;
}

/*
 * FLAGS: bit 0 is the interlaced picture. Bit 2 gives the drawing offset to the
 * GPU. Bits 4 and 5 tell ResetGraph to keep the settings of the GPU.
 */
void Psx_GsInitGraph(int width, int height, int flags, int dither, int rgb24)
{
    width = (u16)width;
    height = (u16)height;
    Psx_ResetGraph((flags >> 4 & 3) == 3 ? 3 : 0);
    memset(&GsDRAWENV, 0, sizeof(GsDRAWENV));
    GsDRAWENV.dtd = (u8)dither;
    LibGpu_PutDrawEnv(&GsDRAWENV);

    memset(&GsDISPENV, 0, sizeof(GsDISPENV));
    GsDISPENV.disp.w = (s16)width;
    GsDISPENV.disp.h = (s16)height;
    GsDISPENV.isinter = flags & 1;
    GsDISPENV.isrgb24 = (u8)rgb24;
    gGs.offsetInGpu = flags & 4;
    Psx_PutDispEnv(&GsDISPENV);

    Gte_Start();
    Psx_SetFarColor(0, 0, 0);
    gGs.position[0] = 0;
    gGs.position[1] = 0;
    gActiveBuffer = 0;
    StartPicture(width, height);
    SetClip();
    SetOffset();
}

/* The same with no reset. The next frame sends the new settings. */
void Psx_GsInitGraph2(int width, int height, int flags, int dither, int rgb24)
{
    width = (u16)width;
    height = (u16)height;
    GsDRAWENV.tpage = 0;
    GsDRAWENV.dtd = (u8)dither;
    GsDRAWENV.dfe = 0;
    GsDRAWENV.isbg = 0;
    GsDISPENV.disp.w = (s16)width;
    GsDISPENV.disp.h = (s16)height;
    GsDISPENV.isinter = flags & 1;
    GsDISPENV.isrgb24 = (u8)rgb24;
    gGs.offsetInGpu = flags & 4;
    StartPicture(width, height);
}

void Psx_GsInit3D(void)
{
    gGs.origin[0] = (s16)(gGs.width / 2);
    gGs.origin[1] = (s16)(gGs.height / 2);
    SetOffset();
    gGs.sortShift = 10;
    Psx_GsSetLightMode(0);
    gGs.sortLimit = 0x3FFF;
}

/* The place of each of the two buffers in the VRAM. */
void Psx_GsDefDispBuff2(int x0, int y0, int x1, int y1)
{
    int i;

    PSDBASEX[0] = (s16)x0;
    PSDBASEX[1] = (s16)x1;
    PSDBASEY[0] = (s16)y0;
    PSDBASEY[1] = (s16)y1;
    for (i = 0; i < 2; i++) {
        gGs.packetX[i] = gGs.offsetInGpu != 0 ? 0 : PSDBASEX[i];
        gGs.packetY[i] = gGs.offsetInGpu != 0 ? 0 : PSDBASEY[i];
    }
}

void Psx_GsDefDispBuff(int x0, int y0, int x1, int y1)
{
    Psx_GsDefDispBuff2(x0, y0, x1, y1);
    SetClip();
    SetOffset();
}

/* The next change of the buffers uses the new center. */
void Psx_GsSetOrign(int x, int y)
{
    gGs.origin[0] = (s16)x;
    gGs.origin[1] = (s16)y;
}

int Psx_GsGetActiveBuff(void)
{
    return gActiveBuffer;
}

/* Show the active buffer, and draw in the other one. */
void Psx_GsSwapDispBuff(void)
{
    GsDISPENV.disp.x = PSDBASEX[gActiveBuffer];
    GsDISPENV.disp.y = PSDBASEY[gActiveBuffer];
    Psx_PutDispEnv(&GsDISPENV);
    Psx_SetDispMask(1);
    gGs.frameCount++;
    if (gGs.frameCount == 0) {
        gGs.frameCount = 1;
    }
    gActiveBuffer = gActiveBuffer == 0;
    SetClip();
    SetOffset();
    if (sSwapListener != NULL) {
        sSwapListener();
    }
}

void Gs_SetSwapListener(void (*listener)(void))
{
    sSwapListener = listener;
}

/* ---- The ordering tables ---- */

void Psx_GsSetWorkBase(u8 *base)
{
    GsOUT_PACKET_P = base;
}

/* The tags of the table are words here. GsOT_TAG has the same 32 bits. */
static unsigned int *TagWord(GsOT_TAG *tag)
{
    return (unsigned int *)(void *)tag;
}

void Psx_GsClearOt(int offset, int point, GsOT *table)
{
    int count = 1 << table->length;

    table->offset = (u32)offset;
    table->point = (u16)point;
    table->tag = table->org + (count - 1);
    LibGpu_ClearOTagR(TagWord(table->org), count);
}

void Psx_GsDrawOt(GsOT *table)
{
    if (sBeforeDraw != NULL) {
        sBeforeDraw();
    }
    LibGpu_DrawOTag(table->tag);
    if (sAfterDraw != NULL) {
        sAfterDraw(table);
    }
}

void Gs_SetDrawListeners(void (*before)(void), void (*after)(const GsOT *table))
{
    sBeforeDraw = before;
    sAfterDraw = after;
}

/* Put all packets of FROM in TO, at the place that the point of FROM gives. The two
   end packets of FROM are not in the new list. */
GsOT *Psx_GsSortOt(GsOT *from, GsOT *to)
{
    unsigned int *last = TagWord(from->org);
    unsigned int *place = TagWord(to->org + (int)(from->point - to->offset));
    unsigned int end = LibGpu_EndLink();

    while (PACKET_LINK(*last) != end) {
        last = Ps1_LinkTarget(PACKET_LINK(*last));
        if (last == NULL) {
            Platform_Stop("A packet of the ordering table has the link 0. The list has no end.");
        }
    }
    PACKET_SET_LINK(*last, *place);
    PACKET_SET_LINK(*place, PS1_LINK(from->tag));
    return to;
}

/* Clear the active buffer before the packets of TABLE. */
void Psx_GsSortClear(int r, int g, int b, GsOT *table)
{
    ClearPacket *packet = &gGs.clear[gActiveBuffer];

    packet->r = (u8)r;
    packet->g = (u8)g;
    packet->b = (u8)b;
    packet->x = PSDBASEX[gActiveBuffer];
    packet->y = PSDBASEY[gActiveBuffer];
    /* A pixel of 24 bits uses 1.5 pixels of the VRAM. */
    packet->w = (s16)(GsDISPENV.isrgb24 ? gGs.width * 3 / 2 : gGs.width);
    packet->h = (s16)gGs.height;
    Psx_AddPrim(table->tag, packet);
}

/* ---- The camera and the lights ---- */

void Psx_GsSetProjection(int distance)
{
    gGteControl[GTE_PROJECTION] = (s16)distance;
}

/* The library also prints a message for another mode, and it changes nothing. */
void Psx_GsSetLightMode(int mode)
{
    if (mode < 0 || mode > 3) {
        fprintf(stderr, "The game called GsSetLightMode with the mode %d. The mode does not change.\n", mode);
        return;
    }
    gGs.lightMode = mode;
}

void Psx_GsSetFogParam(GsFOGPARAM *fog)
{
    gGteControl[GTE_DQA] = fog->dqa;
    gGteControl[GTE_DQB] = fog->dqb;
    Psx_SetFarColor(fog->rfc, fog->gfc, fog->bfc);
}

void Psx_GsSetAmbient(int r, int g, int b)
{
    Gte_SetBackColor(r >> 4, g >> 4, b >> 4);
}

/* Set the direction and the color of the light ID, 0 to 2. The result is -1 if the
   light has no direction. */
int Psx_GsSetFlatLight(int id, GsF_LIGHT *light)
{
    int length = Length(light->vx, light->vy, light->vz);

    if (length == 0) {
        return -1;
    }
    if (id >= 0 && id <= 2) {
        gGs.lightDirection.m[id][0] = (s16)(Fixed(-light->vx) / length);
        gGs.lightDirection.m[id][1] = (s16)(Fixed(-light->vy) / length);
        gGs.lightDirection.m[id][2] = (s16)(Fixed(-light->vz) / length);
        gGs.lightColor.m[0][id] = (s16)((light->r << 12) / 255);
        gGs.lightColor.m[1][id] = (s16)((light->g << 12) / 255);
        gGs.lightColor.m[2][id] = (s16)((light->b << 12) / 255);
    }
    Gte_SetMatrix(GTE_LIGHT_COLOR, &gGs.lightColor);
    return 0;
}

/* The count of bits of the largest of the six numbers, with no sign. */
static int BitsOfView(const int point[6])
{
    unsigned int all = 0;
    int bits = 0;
    int i;

    for (i = 0; i < 6; i++) {
        all |= point[i] < 0 ? 0u - (unsigned int)point[i] : (unsigned int)point[i];
    }
    while (bits < 32 && all >> bits != 0) {
        bits++;
    }
    return bits;
}

/*
 * Make the matrix of the camera. VIEW gives the place of the camera, the place that
 * it looks at, and its roll (rz: 360 * 4096 is a full circle). The result is 1 if
 * the two places are the same. The matrix SCREEN does not change then.
 */
int Psx_GsSetRefView2(GsRVIEW2 *view)
{
    int point[6] = { view->vpx, view->vpy, view->vpz, view->vrx, view->vry, view->vrz };
    MATRIX turn;
    int dx, dy, dz, length, flat, bits, i;

    gGs.view = gGs.aspect;
    if (view->rz != 0) {
        int angle = -view->rz / 360;
        s16 sine = (s16)Psx_rsin(angle), cosine = (s16)Psx_rcos(angle);

        turn = gGs.identity;
        turn.m[0][0] = cosine;
        turn.m[0][1] = (s16)-sine;
        turn.m[1][0] = sine;
        turn.m[1][1] = cosine;
        Gte_MulMatrix(&gGs.view, &turn);
    }

    /* The squares must have room in 32 bits. */
    bits = BitsOfView(point);
    if (bits >= 16) {
        for (i = 0; i < 6; i++) {
            point[i] >>= bits - 15;
        }
    }
    dx = point[3] - point[0];
    dy = point[4] - point[1];
    dz = point[5] - point[2];
    length = Length(dx, dy, dz);
    if (length == 0) {
        return 1;
    }
    flat = Length(dx, 0, dz);

    turn = gGs.identity;
    turn.m[1][1] = (s16)(Fixed(flat) / length);
    turn.m[2][2] = turn.m[1][1];
    turn.m[2][1] = (s16)(Fixed(dy) / length);
    turn.m[1][2] = (s16)-turn.m[2][1];
    Gte_MulMatrix(&gGs.view, &turn);
    if (flat != 0) {
        turn = gGs.identity;
        turn.m[0][0] = (s16)(Fixed(dz) / flat);
        turn.m[2][2] = turn.m[0][0];
        turn.m[2][0] = (s16)(Fixed(dx) / flat);
        turn.m[0][2] = (s16)-turn.m[2][0];
        Gte_MulMatrix(&gGs.view, &turn);
    }
    Gte_ApplyMatrixLV(&gGs.view, (int)(0u - (unsigned int)view->vpx), (int)(0u - (unsigned int)view->vpy),
                      (int)(0u - (unsigned int)view->vpz), gGs.view.t);
    if (view->super != NULL) {
        Gs_FollowSystem(view->super);
    }
    gGs.screen = gGs.view;
    return 0;
}

/* ---- The TIM pictures ---- */

/* The place and the size of one block of a TIM. BLOCK is the word before them: the
   number of bytes in the block. The result is the first word of the data. */
static u32 *ReadTimBlock(u32 *block, s16 *x, s16 *y, u16 *width, u16 *height)
{
    *x = (s16)block[1];
    *y = (s16)(block[1] >> 16);
    *width = (u16)block[2];
    *height = (u16)(block[2] >> 16);
    return &block[3];
}

/* TIM is the word after the first one of the file: the mode. Bit 3 of the mode tells
   that the CLUT is before the picture. With no CLUT, its members do not change. */
void Psx_GsGetTimInfo(u32 *tim, GsIMAGE *image)
{
    u32 *block = &tim[1];

    image->pmode = tim[0];
    if (tim[0] >> 3 & 1) {
        image->clut = ReadTimBlock(block, &image->cx, &image->cy, &image->cw, &image->ch);
        block += block[0] / 4;
    }
    image->pixel = ReadTimBlock(block, &image->px, &image->py, &image->pw, &image->ph);
}
