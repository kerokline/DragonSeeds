#ifndef GPU_H
#define GPU_H
/*
 * The software model of the PS1 GPU, with the full VRAM (docs/native-plan.md,
 * "Decisions"). The functions of LIBGPU (libgpu.c) write words to its two ports,
 * as the library does. A command is complete when the call returns.
 *
 * Ready: the fill, the copies to, from and in the VRAM, the polygons, the lines with
 * two ends, the rectangles and the sprites, the settings, and the display. Each other
 * command stops the program.
 */

#define GPU_VRAM_WIDTH 1024
#define GPU_VRAM_HEIGHT 512

/* A pixel has 5 bits for red (the low bits), green and blue, and the mask bit. */
extern unsigned short gGpuVram[GPU_VRAM_HEIGHT][GPU_VRAM_WIDTH];

/* The part of the VRAM that the screen shows, and the shape of the picture. */
typedef struct {
    int on;
    int x, y;             /* the place in the VRAM */
    int left, right;      /* the horizontal range, in clocks of the GPU */
    int top, bottom;      /* the vertical range, in lines */
    unsigned int mode;    /* the low 8 bits of the command 0x08 */
} GpuDisplay;

/* GP0: a command, or the data of a command. */
void Gpu_Write(unsigned int word);

/* GP1: the control port. */
void Gpu_Control(unsigned int word);

/* A read of GP0: pixels of a copy from the VRAM, or the answer of a query. */
unsigned int Gpu_Read(void);

/* The low 11 bits of the status: the texture page and the drawing mode. */
unsigned int Gpu_DrawMode(void);

const GpuDisplay *Gpu_GetDisplay(void);

/* A function that sees each word before the GPU does. A test uses it. PORT is
   0 for GP0 and 1 for GP1. Null removes it. */
typedef void (*GpuListener)(int port, unsigned int word);
void Gpu_SetListener(GpuListener listener);

#endif
