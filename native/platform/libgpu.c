/*
 * LIBGPU: the packets, the copies of images, and the two environments. The text is in
 * libgpu_font.c.
 *
 * The behavior was read from the library code of the US exe: the objects SYS and
 * P00 to P19 of LIBGPU. The JP code of these objects is the same. tools/native/picture_record.lua
 * records the words that the library sends, and picture_test.c compares them.
 *
 * On the PS1 the GPU works while the CPU goes on, and the library has a queue. Here
 * each command is complete when the function returns. So the queue is always empty,
 * and DrawSync has nothing to wait for.
 *
 * Two things are left out. ResetGraph on the PS1 prints two addresses. And the
 * library writes the limits of a size back to the rectangle of the game: here the
 * rectangle does not change.
 */
#include <stddef.h>
#include <string.h>

#include "gpu.h"
#include "libgpu.h"
#include "platform.h"
#include "ps1_addr.h"

void *Psx_ResetCallback(void);

/* The environments of the last call. 0xFF in each byte: there was no call. */
static DISPENV sDisplay;

static int Limit(int value, int low, int high)
{
    return value < low ? low : value > high ? high : value;
}

/* ---- The settings of the GPU, as words ---- */

/* The area of a picture at the left side of the wide picture has columns below 0 (gpu.h). */
static unsigned int AreaWord(unsigned int command, int x, int y)
{
    unsigned int column = (unsigned int)Limit((s16)x, 0, GPU_VRAM_WIDTH - 1);
    unsigned int line = (unsigned int)Limit((s16)y, 0, GPU_VRAM_HEIGHT - 1);

    if (Gpu_Sides() != 0 && (s16)x < 0) {
        column = GPU_AREA_LEFT | ((unsigned int)Limit((s16)x, -Gpu_Sides(), 0) & 0x3FF);
    }
    return command << 24 | line << 10 | column;
}

static unsigned int TextureWindowWord(const RECT *window)
{
    unsigned int x = (window->x & 0xFFu) >> 3;
    unsigned int y = (window->y & 0xFFu) >> 3;
    unsigned int width = ((unsigned int)-window->w & 0xFF) >> 3;
    unsigned int height = ((unsigned int)-window->h & 0xFF) >> 3;

    return 0xE2000000u | y << 15 | x << 10 | height << 5 | width;
}

static unsigned int PlaceWord(int x, int y)
{
    return ((unsigned int)y & 0xFFFF) << 16 | ((unsigned int)x & 0xFFFF);
}

static unsigned int ColorWord(unsigned int command, int r, int g, int b)
{
    return command << 24 | ((unsigned int)b & 0xFF) << 16 | ((unsigned int)g & 0xFF) << 8 | ((unsigned int)r & 0xFF);
}

/* 1 if the command 0x02 can clear this part: it has steps of 64 pixels here. */
static int CanFill(const RECT *rect, int width)
{
    return (rect->x & 0x3F) == 0 && (width & 0x3F) == 0;
}

/* ---- The start ---- */

/*
 * MODE 0, 3 and 5 start the library again and forget the environments. 0 and 5
 * also reset the GPU. Each other mode only ends the work of the GPU.
 */
void Psx_ResetGraph(int mode)
{
    switch (mode & 7) {
    case 0:
    case 3:
    case 5:
        Psx_ResetCallback();
        if ((mode & 7) == 3) {
            Gpu_Control(0x02000000);
            Gpu_Control(0x01000000);
        } else {
            Gpu_Control(0x00000000);
        }
        memset(&sDisplay, 0xFF, sizeof(sDisplay));
        break;
    default:
        Gpu_Control(0x02000000);
        Gpu_Control(0x01000000);
        break;
    }
}

int Psx_DrawSync(int mode)
{
    (void)mode; /* 0 waits for the end, and 1 gives the count that is left: 0 */
    return 0;
}

/* ---- The display ---- */

void Psx_SetDispMask(int on)
{
    if (!on) {
        /* The next PutDispEnv then sends all its settings. */
        memset(&sDisplay, 0xFF, sizeof(sDisplay));
    }
    Gpu_Control(on ? 0x03000000 : 0x03000001);
}

/* The widths of the screen. A width takes the first row that has room for it. */
static const struct {
    int width;         /* the largest width of the row */
    unsigned int mode; /* the bits of the command 0x08 */
    int clocks;        /* the clocks of the GPU for one pixel */
    int left;          /* the start of the picture on an NTSC screen, in clocks */
    int pixels;        /* the pixels of the full range */
} sWidths[] = {
    { 280, 0x00, 10, 590, 256 },
    { 352, 0x01, 8, 600, 320 },
    { 400, 0x40, 7, 539, 384 },
    { 560, 0x02, 5, 615, 512 },
    { 0x7FFF, 0x03, 4, 620, 640 },
};

/* The two ranges of the screen: the commands 0x06 and 0x07. */
static void SendRanges(const DISPENV *env, int row)
{
    int clocks = sWidths[row].clocks;
    int span = sWidths[row].pixels * clocks;
    int left = sWidths[row].left + env->screen.x * clocks;
    int top = env->screen.y + 0x10;
    int bottom = top + (env->screen.h != 0 ? env->screen.h : 240);
    int right;

    /* The unit of the width and of the position is 1/256 of the full range. */
    if (env->screen.w != 0) {
        span = span * env->screen.w >> 8;
    }
    right = left + span;
    left = Limit(left, 0x1F4, 0xCB2);
    right = right < left + clocks * 4 ? left + clocks * 4 : Limit(right, 0, 0xCDA);
    top = Limit(top, 0x10, 0x101);
    bottom = bottom < top + 2 ? top + 2 : Limit(bottom, 0, 0x102);
    Gpu_Control(0x06000000u | ((unsigned int)right & 0xFFF) << 12 | ((unsigned int)left & 0xFFF));
    Gpu_Control(0x07000000u | ((unsigned int)bottom & 0x3FF) << 10 | ((unsigned int)top & 0x3FF));
}

static int SameRect(const RECT *a, const RECT *b)
{
    return a->x == b->x && a->y == b->y && a->w == b->w && a->h == b->h;
}

/*
 * Send the display settings that changed since the last call. The library uses
 * pad0 for the video mode, which is always 0 (NTSC): no code of the two discs
 * calls SetVideoMode.
 */
DISPENV *Psx_PutDispEnv(DISPENV *env)
{
    int row = 0;
    int modeChanged;

    while (env->disp.w > sWidths[row].width) {
        row++;
    }
    Gpu_Control(0x05000000u | ((unsigned int)env->disp.y & 0x3FF) << 10 | ((unsigned int)env->disp.x & 0x3FF));

    modeChanged = env->isinter != sDisplay.isinter || env->isrgb24 != sDisplay.isrgb24 ||
                  env->pad0 != sDisplay.pad0 || env->pad1 != sDisplay.pad1 || !SameRect(&env->disp, &sDisplay.disp);
    if (modeChanged) {
        unsigned int mode = 0x08000000u | sWidths[row].mode;

        if (env->isrgb24) {
            mode |= 0x10;
        }
        if (env->isinter) {
            mode |= 0x20;
        }
        if (env->disp.h > 256) {
            mode |= 0x24; /* 480 lines, interlaced */
        }
        Gpu_Control(mode);
    }
    if (modeChanged || !SameRect(&env->screen, &sDisplay.screen)) {
        env->pad0 = 0;
        SendRanges(env, row);
    }
    sDisplay = *env;
    return env;
}

/* Fill ENV with a part of the VRAM and the values that the library uses. */
DISPENV *Psx_SetDefDispEnv(DISPENV *env, int x, int y, int w, int h)
{
    memset(env, 0, sizeof(*env));
    env->disp.x = (short)x;
    env->disp.y = (short)y;
    env->disp.w = (short)w;
    env->disp.h = (short)h;
    return env;
}

/* ---- The drawing environment ---- */

/*
 * Make the words of the environment in its own packet, and send them. The packet
 * is the last one of a list, so its link is the end.
 */
DRAWENV *LibGpu_PutDrawEnv(DRAWENV *env)
{
    unsigned int *words = &env->dr_env[1];
    int count = 0;

    words[count++] = AreaWord(0xE3, env->clip.x, env->clip.y);
    words[count++] = AreaWord(0xE4, env->clip.x + env->clip.w - 1, env->clip.y + env->clip.h - 1);
    words[count++] = 0xE5000000u | ((unsigned int)env->ofs[1] & 0x7FF) << 11 | ((unsigned int)env->ofs[0] & 0x7FF);
    words[count++] = 0xE1000000u | (env->dtd ? 0x200u : 0) | (env->dfe ? 0x400u : 0) | (env->tpage & 0x9FFu);
    words[count++] = TextureWindowWord(&env->tw);
    words[count++] = 0xE6000000u;
    if (env->isbg) {
        int width = Limit(env->clip.w, 0, GPU_VRAM_WIDTH - 1);
        int height = Limit(env->clip.h, 0, GPU_VRAM_HEIGHT - 1);

        if (CanFill(&env->clip, width)) {
            words[count++] = ColorWord(0x02, env->r0, env->g0, env->b0);
            words[count++] = PlaceWord(env->clip.x, env->clip.y);
        } else {
            words[count++] = ColorWord(0x60, env->r0, env->g0, env->b0);
            words[count++] = PlaceWord(env->clip.x - env->ofs[0], env->clip.y - env->ofs[1]);
        }
        words[count++] = PlaceWord(width, height);
    }
    env->dr_env[0] = (unsigned int)count << 24 | PS1_LINK_END;
    LibGpu_DrawOTag(env->dr_env);
    return env;
}

/* ---- The images ---- */

/* Clear a part of the VRAM. The function keeps the area and the offset. */
int Psx_ClearImage(RECT *rect, int r, int g, int b)
{
    int width = Limit(rect->w, 0, GPU_VRAM_WIDTH - 1);
    int height = Limit(rect->h, 0, GPU_VRAM_HEIGHT - 1);
    unsigned int mode = 0xE1000000u | Gpu_DrawMode();

    if (CanFill(rect, width)) {
        Gpu_Write(0xE6000000);
        Gpu_Write(mode);
        Gpu_Write(ColorWord(0x02, r, g, b));
        Gpu_Write(PlaceWord(rect->x, rect->y));
        Gpu_Write(PlaceWord(width, height));
    } else {
        unsigned int before[3];
        unsigned int i;

        for (i = 0; i < 3; i++) {
            Gpu_Control(0x10000003 + i);
            before[i] = Gpu_Read();
        }
        Gpu_Write(0xE3000000);
        Gpu_Write(0xE4FFFFFF);
        Gpu_Write(0xE5000000);
        Gpu_Write(0xE6000000);
        Gpu_Write(mode);
        Gpu_Write(ColorWord(0x60, r, g, b));
        Gpu_Write(PlaceWord(rect->x, rect->y));
        Gpu_Write(PlaceWord(width, height));
        for (i = 0; i < 3; i++) {
            Gpu_Write((0xE3 + i) << 24 | before[i]);
        }
    }
    return 0;
}

/* Start a copy, and give the number of its words. The result is 0 if the copy has
   no pixel. */
static int StartCopy(unsigned int command, const RECT *rect)
{
    int width = Limit(rect->w, 0, GPU_VRAM_WIDTH);
    int height = Limit(rect->h, 0, GPU_VRAM_HEIGHT);

    if (width * height == 0) {
        return 0;
    }
    Gpu_Control(0x04000000);
    Gpu_Write(0x01000000);
    Gpu_Write(command << 24);
    Gpu_Write(PlaceWord(rect->x, rect->y));
    Gpu_Write(PlaceWord(width, height));
    return (width * height + 1) / 2;
}

/* Copy an image to the VRAM. The result is -1 if it has no pixel. */
int Psx_LoadImage(RECT *rect, unsigned int *data)
{
    int count = StartCopy(0xA0, rect);
    int i;

    for (i = 0; i < count; i++) {
        Gpu_Write(data[i]);
    }
    return count > 0 ? 0 : -1;
}

/* Copy a part of the VRAM to memory. */
int Psx_StoreImage(RECT *rect, unsigned int *data)
{
    int count = StartCopy(0xC0, rect);
    int i;

    for (i = 0; i < count; i++) {
        data[i] = Gpu_Read();
    }
    return count > 0 ? 0 : -1;
}

/* Copy a part of the VRAM to the place X, Y. */
int Psx_MoveImage(RECT *rect, int x, int y)
{
    if (rect->w == 0 || rect->h == 0) {
        return -1;
    }
    Gpu_Write(0x80000000);
    Gpu_Write(PlaceWord(rect->x, rect->y));
    Gpu_Write(PlaceWord(x, y));
    Gpu_Write(PlaceWord(rect->w, rect->h));
    return 0;
}

/* ---- The ordering tables ---- */

unsigned int LibGpu_EndLink(void)
{
    static unsigned int first[5], last[5];

    if (first[0] == 0) {
        last[0] = 4u << 24 | PS1_LINK_END;
        first[1] = 0x80000000u;
        first[4] = 1u << 16 | 2;
        first[0] = 4u << 24 | PS1_LINK(last);
    }
    return PS1_LINK(first);
}

/* Make a table of COUNT empty entries. The list starts at the last entry. */
void LibGpu_ClearOTagR(unsigned int *table, int count)
{
    int i;

    for (i = count - 1; i > 0; i--) {
        table[i] = PS1_LINK(&table[i - 1]);
    }
    table[0] = LibGpu_EndLink();
}

static void (*sPacketListener)(void *packet);

void LibGpu_SetPacketListener(void (*listener)(void *packet))
{
    sPacketListener = listener;
}

/* Put a packet after an entry of a table. */
void Psx_AddPrim(void *table, void *packet)
{
    unsigned int *entry = table;
    unsigned int *tag = packet;

    PACKET_SET_LINK(*tag, *entry);
    PACKET_SET_LINK(*entry, PS1_LINK(packet));
    if (sPacketListener != NULL) {
        sPacketListener(packet);
    }
}

/* More packets than the memory of a PS1 can hold: the list has a loop. */
#define PACKET_COUNT_MAX (0x200000 / 4)

/* Send each packet of a list to the GPU. */
void LibGpu_DrawOTag(const void *table)
{
    const unsigned int *packet = table;
    int count;

    for (count = 0; count < PACKET_COUNT_MAX; count++) {
        unsigned int tag = packet[0];
        unsigned int i;

        for (i = 1; i <= tag >> 24; i++) {
            Gpu_Write(packet[i]);
        }
        if (PACKET_LINK(tag) == PS1_LINK_END) {
            return;
        }
        packet = Ps1_LinkTarget(PACKET_LINK(tag));
        if (packet == NULL) {
            Platform_Stop("A packet of the ordering table has the link 0. The list has no end.");
        }
    }
    Platform_Stop("The ordering table has a loop. The list has no end.");
}

/* ---- The packets ---- */

/* The number of a texture page. TYPE is 0 for 4 bits, 1 for 8 bits and 2 for 15 bits.
   MIX is how a transparent pixel mixes with the picture. */
u16 Psx_GetTPage(int type, int mix, int x, int y)
{
    return (u16)((type & 3) << 7 | (mix & 3) << 5 | (y & 0x100) >> 4 | (x & 0x3FF) >> 6 | (y & 0x200) << 2);
}

u16 Psx_GetClut(int x, int y)
{
    return (u16)((unsigned int)y << 6 | (x >> 4 & 0x3F));
}

/* The first bytes of a drawing packet. The length is the count of its words. */
enum { PACKET_LENGTH = 3, PACKET_CODE = 7 };

static void SetBit(u8 *packet, int bit, int on)
{
    packet[PACKET_CODE] = (u8)(on ? packet[PACKET_CODE] | bit : packet[PACKET_CODE] & ~bit);
}

void Psx_SetSemiTrans(void *packet, int on)
{
    SetBit(packet, 2, on);
}

/* ON: the picture of the texture, with no color of the packet. */
void Psx_SetShadeTex(void *packet, int on)
{
    SetBit(packet, 1, on);
}

static void SetCode(u8 *packet, int length, int code)
{
    packet[PACKET_LENGTH] = (u8)length;
    packet[PACKET_CODE] = (u8)code;
}

void Psx_SetPolyFT4(void *packet)
{
    SetCode(packet, 9, 0x2C);
}

void Psx_SetPolyG4(void *packet)
{
    SetCode(packet, 8, 0x38);
}

void Psx_SetPolyGT4(void *packet)
{
    SetCode(packet, 12, 0x3C);
}

/* Make a packet that sets the drawing area. */
void Psx_SetDrawArea(unsigned int *packet, RECT *area)
{
    ((u8 *)packet)[PACKET_LENGTH] = 2;
    packet[1] = AreaWord(0xE3, area->x, area->y);
    packet[2] = AreaWord(0xE4, area->x + area->w - 1, area->y + area->h - 1);
}
