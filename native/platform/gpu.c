/*
 * The software model of the PS1 GPU (gpu.h).
 *
 * The behavior of the commands is from public documents of the hardware, and
 * native/tests/picture_test.c compares the VRAM with the VRAM of the emulator.
 */
#include <stddef.h>
#include <string.h>

#include "gpu.h"
#include "platform.h"

unsigned short gGpuVram[GPU_VRAM_HEIGHT][GPU_VRAM_WIDTH];

#define COMMAND_MAX 4 /* the words of the longest command that is ready */

/* A copy between the CPU and the VRAM. */
typedef struct {
    int x, y, width, height;
    int column, row; /* the next pixel */
    int left;        /* the pixels that are left */
} Transfer;

static GpuListener sListener;

/* The command that waits for more words. */
static unsigned int sWords[COMMAND_MAX];
static int sWordCount;
static Transfer sToVram;
static Transfer sFromVram;
static unsigned int sAnswer;

/* The settings of the commands 0xE1 to 0xE6, with no command number. */
static unsigned int sMode;
static unsigned int sTextureWindow;
static unsigned int sAreaStart;
static unsigned int sAreaEnd;
static unsigned int sOffset;
static unsigned int sMask;

/* The values of a reset. */
static const GpuDisplay sDisplayAtReset = { 0, 0, 0, 0x200, 0xC00, 0x10, 0x100, 0 };
static GpuDisplay sDisplay = { 0, 0, 0, 0x200, 0xC00, 0x10, 0x100, 0 };

/* The low 11 bits of VALUE, with their sign. */
static int Signed11(unsigned int value)
{
    return (int)((value & 0x7FF) ^ 0x400) - 0x400;
}

static unsigned short ColorTo15Bits(unsigned int color)
{
    return (unsigned short)((color >> 3 & 0x1F) | (color >> 11 & 0x1F) << 5 | (color >> 19 & 0x1F) << 10);
}

/* Write one pixel with the mask settings. The VRAM has no edge: a place after
   the last column or line is at the start again. */
static void PutPixel(int x, int y, unsigned int pixel)
{
    unsigned short *place = &gGpuVram[y & (GPU_VRAM_HEIGHT - 1)][x & (GPU_VRAM_WIDTH - 1)];

    if ((sMask & 2) && (*place & 0x8000)) {
        return;
    }
    *place = (unsigned short)(pixel | (sMask & 1) << 15);
}

static unsigned int GetPixel(int x, int y)
{
    return gGpuVram[y & (GPU_VRAM_HEIGHT - 1)][x & (GPU_VRAM_WIDTH - 1)];
}

/* Command 0x02. It has steps of 16 pixels, and it uses no mask, no area and no
   offset. */
static void Fill(void)
{
    unsigned short color = ColorTo15Bits(sWords[0]);
    int x = (int)(sWords[1] & 0x3F0);
    int y = (int)(sWords[1] >> 16 & 0x1FF);
    int width = (int)(((sWords[2] & 0x3FF) + 0xF) & ~0xFu);
    int height = (int)(sWords[2] >> 16 & 0x1FF);
    int row, column;

    for (row = 0; row < height; row++) {
        for (column = 0; column < width; column++) {
            gGpuVram[(y + row) & (GPU_VRAM_HEIGHT - 1)][(x + column) & (GPU_VRAM_WIDTH - 1)] = color;
        }
    }
}

/* Command 0x60: a rectangle of one color. */
static void FlatRectangle(void)
{
    unsigned short color = ColorTo15Bits(sWords[0]);
    int left = Signed11(sWords[1]) + Signed11(sOffset);
    int top = Signed11(sWords[1] >> 16) + Signed11(sOffset >> 11);
    int right = left + (int)(sWords[2] & 0x3FF) - 1;
    int bottom = top + (int)(sWords[2] >> 16 & 0x1FF) - 1;
    int areaLeft = (int)(sAreaStart & 0x3FF), areaTop = (int)(sAreaStart >> 10 & 0x1FF);
    int areaRight = (int)(sAreaEnd & 0x3FF), areaBottom = (int)(sAreaEnd >> 10 & 0x1FF);
    int x, y;

    left = left > areaLeft ? left : areaLeft;
    top = top > areaTop ? top : areaTop;
    right = right < areaRight ? right : areaRight;
    bottom = bottom < areaBottom ? bottom : areaBottom;
    for (y = top; y <= bottom; y++) {
        for (x = left; x <= right; x++) {
            PutPixel(x, y, color);
        }
    }
}

/* The place and the size of a copy. The size 0 is the largest size. */
static Transfer MakeTransfer(unsigned int place, unsigned int size)
{
    Transfer transfer;

    transfer.x = (int)(place & 0x3FF);
    transfer.y = (int)(place >> 16 & 0x1FF);
    transfer.width = (int)(((size & 0xFFFF) - 1) & 0x3FF) + 1;
    transfer.height = (int)(((size >> 16) - 1) & 0x1FF) + 1;
    transfer.column = 0;
    transfer.row = 0;
    transfer.left = transfer.width * transfer.height;
    return transfer;
}

/* Go to the next pixel. */
static void NextPixel(Transfer *transfer)
{
    transfer->left--;
    transfer->column++;
    if (transfer->column == transfer->width) {
        transfer->column = 0;
        transfer->row++;
    }
}

/* Command 0x80. The pixels go one after the other, from the left and the top. A
   copy to a place that overlaps its source is not checked against a PS1. */
static void CopyInVram(void)
{
    Transfer from = MakeTransfer(sWords[1], sWords[3]);
    Transfer to = MakeTransfer(sWords[2], sWords[3]);

    while (from.left > 0) {
        PutPixel(to.x + from.column, to.y + from.row, GetPixel(from.x + from.column, from.y + from.row));
        NextPixel(&from);
    }
}

static void WriteTransfer(unsigned int word)
{
    int half;

    /* The last word has one pixel that is not used if the count is odd. */
    for (half = 0; half < 2 && sToVram.left > 0; half++) {
        PutPixel(sToVram.x + sToVram.column, sToVram.y + sToVram.row, word >> half * 16 & 0xFFFF);
        NextPixel(&sToVram);
    }
}

/* The number of words of a command. */
static int CommandLength(unsigned int command)
{
    switch (command) {
    case 0x00: /* nothing */
    case 0x01: /* clear the texture cache: the model has no cache */
    case 0xE1:
    case 0xE2:
    case 0xE3:
    case 0xE4:
    case 0xE5:
    case 0xE6:
        return 1;
    case 0x02:
    case 0x60:
    case 0xA0:
    case 0xC0:
        return 3;
    case 0x80:
        return 4;
    default:
        Platform_Stop("The game sent the command 0x%02X to the GPU. "
                      "The native build does not have this command yet.", command);
    }
}

static void RunCommand(void)
{
    unsigned int value = sWords[0] & 0xFFFFFF;

    switch (sWords[0] >> 24) {
    case 0x02: Fill(); break;
    case 0x60: FlatRectangle(); break;
    case 0x80: CopyInVram(); break;
    case 0xA0: sToVram = MakeTransfer(sWords[1], sWords[2]); break;
    case 0xC0: sFromVram = MakeTransfer(sWords[1], sWords[2]); break;
    case 0xE1: sMode = value & 0x3FFF; break;
    case 0xE2: sTextureWindow = value & 0xFFFFF; break;
    case 0xE3: sAreaStart = value & 0xFFFFF; break;
    case 0xE4: sAreaEnd = value & 0xFFFFF; break;
    case 0xE5: sOffset = value & 0x3FFFFF; break;
    case 0xE6: sMask = value & 3; break;
    default: break;
    }
}

void Gpu_Write(unsigned int word)
{
    if (sListener != NULL) {
        sListener(0, word);
    }
    if (sToVram.left > 0) {
        WriteTransfer(word);
        return;
    }
    sWords[sWordCount++] = word;
    if (sWordCount == CommandLength(sWords[0] >> 24)) {
        sWordCount = 0;
        RunCommand();
    }
}

/* End the command that waits, and the copy that is not complete. */
static void ClearCommand(void)
{
    sWordCount = 0;
    sToVram.left = 0;
    sFromVram.left = 0;
}

static void Reset(void)
{
    ClearCommand();
    sMode = 0;
    sTextureWindow = 0;
    sAreaStart = 0;
    sAreaEnd = 0;
    sOffset = 0;
    sMask = 0;
    sDisplay = sDisplayAtReset;
}

/* Command 0x10: a query. The next read gives the answer. The other numbers of a
   query leave the last answer. */
static void Query(unsigned int number)
{
    switch (number & 7) {
    case 2: sAnswer = sTextureWindow; break;
    case 3: sAnswer = sAreaStart; break;
    case 4: sAnswer = sAreaEnd; break;
    case 5: sAnswer = sOffset; break;
    default: break;
    }
}

void Gpu_Control(unsigned int word)
{
    if (sListener != NULL) {
        sListener(1, word);
    }
    switch (word >> 24) {
    case 0x00: Reset(); break;
    case 0x01: ClearCommand(); break;
    case 0x02: break; /* clear the interrupt of the GPU: no command raises it */
    case 0x03: sDisplay.on = !(word & 1); break;
    case 0x04: break; /* the direction of the DMA: the model has no DMA */
    case 0x05:
        sDisplay.x = (int)(word & 0x3FF);
        sDisplay.y = (int)(word >> 10 & 0x1FF);
        break;
    case 0x06:
        sDisplay.left = (int)(word & 0xFFF);
        sDisplay.right = (int)(word >> 12 & 0xFFF);
        break;
    case 0x07:
        sDisplay.top = (int)(word & 0x3FF);
        sDisplay.bottom = (int)(word >> 10 & 0x3FF);
        break;
    case 0x08: sDisplay.mode = word & 0xFF; break;
    case 0x10: Query(word); break;
    default:
        Platform_Stop("The game sent the command 0x%02X to the control port of the GPU. "
                      "The native build does not have this command.", word >> 24);
    }
}

unsigned int Gpu_Read(void)
{
    unsigned int word = 0;
    int half;

    if (sFromVram.left == 0) {
        return sAnswer;
    }
    for (half = 0; half < 2 && sFromVram.left > 0; half++) {
        word |= GetPixel(sFromVram.x + sFromVram.column, sFromVram.y + sFromVram.row) << half * 16;
        NextPixel(&sFromVram);
    }
    return word;
}

unsigned int Gpu_DrawMode(void)
{
    return sMode & 0x7FF;
}

const GpuDisplay *Gpu_GetDisplay(void)
{
    return &sDisplay;
}

void Gpu_SetListener(GpuListener listener)
{
    sListener = listener;
}
