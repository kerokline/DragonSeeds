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

/*
 * The sides of the wide picture (wide_select.h). The PS1 does not have them. The game keeps its
 * textures in the VRAM next to the picture, so the sides have their own memory. Its lines are the
 * lines of the VRAM, and it has the columns left of the picture, and then the columns right of it.
 *
 * A drawing command goes to the sides too if the drawing area has the full width of the picture,
 * the columns 0 to 319. The pixels in the VRAM are the same with the sides and without them.
 *
 * A smaller area can start in the left side. The commands 0xE3 and 0xE4 have no negative column, so
 * the bit GPU_AREA_LEFT, which the PS1 does not use, makes the column 1024 less.
 */
#define GPU_AREA_LEFT 0x80000u
#define GPU_PICTURE_WIDTH 320
#define GPU_SIDE_MAX 120
extern unsigned short gGpuSides[GPU_VRAM_HEIGHT][2 * GPU_SIDE_MAX];

/* Set the number of columns at each side, and make them black. 0 is the PS1. If there are fewer columns than
   before, but not 0, the ones next to the picture keep their pixels. */
void Gpu_SetSides(int columns);

/*
 * The game can copy its picture to another place of the VRAM and show the copy later. The copy has no sides.
 * Gpu_KeepSides keeps the sides of the picture that starts at LINE. After Gpu_ShowKeptSides(1), a clear of the
 * full width gives the sides these pixels and not its color. The VRAM does not change. If there are now fewer
 * columns at each side, the ones next to the picture show.
 */
void Gpu_KeepSides(int line);
void Gpu_ShowKeptSides(int isOn);

/* Give the kept sides other pixels, in the form of gGpuSides, with COLUMNS at each side. */
#define GPU_KEPT_LINES 240
void Gpu_SetKeptSides(unsigned short pixels[GPU_KEPT_LINES][2 * GPU_SIDE_MAX], int columns);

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

int Gpu_Sides(void);

/*
 * Mix a column of HEIGHT drawn pixels with the column FROM: PART is the part of FROM, from 0 to 1. The places
 * are those of a drawing command. smooth_battle.c draws the end of a bar at a part of a column with it.
 */
void Gpu_MixColumn(int x, int y, int height, int from, double part);

/*
 * Keep all of the GPU, with the VRAM and the sides, and put it back later. Between the two calls,
 * the listener sees no word. smooth_battle.c draws a picture then that the game does not know.
 */
void Gpu_Save(void);
void Gpu_PutBack(void);

const GpuDisplay *Gpu_GetDisplay(void);

/* A function that sees each word before the GPU does. A test uses it. PORT is
   0 for GP0 and 1 for GP1. Null removes it. */
typedef void (*GpuListener)(int port, unsigned int word);
void Gpu_SetListener(GpuListener listener);

#endif
