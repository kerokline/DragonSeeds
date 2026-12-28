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
#define GPU_PICTURE_HEIGHT 240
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
void Gpu_GetKeptSides(unsigned short pixels[GPU_KEPT_LINES][2 * GPU_SIDE_MAX]);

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
 * are those of a drawing command. renderer.c draws the end of a bar at a part of a column with it.
 */
void Gpu_MixColumn(int x, int y, int height, int from, double part);

/* All settings of the GPU. gGpuVram, gGpuSides and the kept sides have the pixels. */
typedef struct {
    unsigned int mode, textureWindow, areaStart, areaEnd, offset, mask;
    GpuDisplay display;
    int sides, keptSides, showsKept;
} GpuSettings;

/* The renderer (renderer.h) has a GPU of its own, and it starts from the settings of the one of the game. */
void Gpu_GetSettings(GpuSettings *settings);
void Gpu_SetSettings(const GpuSettings *settings);

/*
 * The fine picture: 1 to GPU_SCALE_MAX pixels for each pixel of the PS1, in the two directions. After Gpu_StartFine, all
 * drawing commands draw in it and not in the VRAM. The picture has 240 lines of the VRAM, from LINE. Its columns are
 * those of the left side (GPU_SIDE_MAX), of the picture and of the right side.
 *
 * There are three fine pictures. BUFFER is the one that the commands draw in. It starts black, or with the pixels of the
 * VRAM and the sides, or with those of the fine picture FROM. If FROM is BUFFER, it keeps its pixels.
 *
 * The place in a command can then have a part of a pixel, in 1/32. The PS1 uses only 11 bits of each number, and the
 * other 5 are copies of the sign. Gpu_FinePlace changes these 5 bits, so a usual place has no part.
 * renderer.c moves the parts of a scene by less than a pixel with it.
 *
 * Only the GPU of the renderer has it (GPU_HAS_FINE_PICTURE, in CMakeLists.txt). The GPU of the game has no Gpu_StartFine.
 */
#define GPU_SCALE_MAX 9 /* 240 lines are then 2160 lines, as on a screen of 4K */
#define GPU_FINE_COLUMNS (GPU_PICTURE_WIDTH + 2 * GPU_SIDE_MAX) /* times the scale */
#define GPU_FINE_BUFFERS 3
enum { GPU_FINE_BLACK = -1, GPU_FINE_VRAM = -2 };
void Gpu_SetFineScale(int scale); /* the fine pictures lose their pixels */
int Gpu_FineScale(void);
void Gpu_StartFine(int line, int buffer, int from, int columns); /* the screen shows COLUMNS at each side */
void Gpu_EndFine(void);
const unsigned short *Gpu_FineRow(int row); /* of the last fine picture. Not with a drawer */
unsigned int Gpu_FinePlace(double x, double y);

/*
 * The GPU draws the fine picture in bands, at Gpu_EndFine. RUNNER can run the bands on some threads: it calls WORK one
 * time for each number below COUNT, and it returns after the last call. With no runner, this thread runs all bands.
 */
typedef void (*GpuRunner)(void (*work)(int number), int count);
void Gpu_SetRunner(GpuRunner runner);
void Gpu_Run(void (*work)(int number), int count);

/*
 * A drawer can draw the fine picture in place of this model, for example with the graphics card (fine_card.h). It gets the
 * commands and the settings at the first of them. The memory of a GpuFineStart stays the same from the start to the end
 * of a picture. Only ChangeVram comes before a change of it.
 */
typedef struct FineTexture FineTexture; /* a picture of the drawer */
typedef struct {
    int line, buffer, from, scale, columns;                /* of Gpu_StartFine */
    const unsigned short *vram, *sides, *kept;             /* gGpuVram, gGpuSides and the kept sides */
} GpuFineStart;
typedef struct {
    int (*isReady)(void);                                  /* 0: the model draws the next pictures */
    void (*start)(const GpuFineStart *start);
    void (*draw)(const unsigned int *words, int count, const GpuSettings *settings);
    void (*changeVram)(void);
    void (*mixColumn)(int x, int y, int height, int from, double part); /* the places in the VRAM, with no offset */
    FineTexture *(*end)(void);                             /* null after an error. The caller must release it */
    void (*release)(FineTexture *texture);                 /* it can be null */
} GpuFineDrawer;
void Gpu_SetFineDrawer(const GpuFineDrawer *drawer);
const GpuFineDrawer *Gpu_FineDrawer(void); /* null if the model draws the fine picture */
/* The picture of the last Gpu_EndFine for the caller, one time, or null. The drawer gets OLD back, if it is not null. */
FineTexture *Gpu_TakeFineTexture(FineTexture *old);

const GpuDisplay *Gpu_GetDisplay(void);

/* A function that sees each word before the GPU does. A test uses it. PORT is
   0 for GP0 and 1 for GP1. Null removes it. */
typedef void (*GpuListener)(int port, unsigned int word);
void Gpu_SetListener(GpuListener listener);

#endif
