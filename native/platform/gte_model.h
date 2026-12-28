#ifndef GTE_MODEL_H
#define GTE_MODEL_H
/*
 * The model of the GTE (coprocessor 2): its data registers and its commands. The
 * control registers are in libgte.h.
 *
 * Each command gives the same registers and the same flags as the PS1 (psx-spx,
 * "Geometry Transformation Engine"). model_test.c compares them with a record from the
 * emulator. A command needs no time here.
 */
#include "psyq.h"

/* The numbers of the data registers. */
enum {
    GTE_VXY0 = 0,       /* three points: x and y in one register, z in the next one */
    GTE_VZ0 = 1,
    GTE_RGBC = 6,       /* a color, and the code of a packet in the high 8 bits */
    GTE_OTZ = 7,
    GTE_IR0 = 8,        /* IR0 to IR3 */
    GTE_SXY0 = 12,      /* the last three places on the screen */
    GTE_SXY2 = 14,
    GTE_SZ0 = 16,       /* the last four depths */
    GTE_SZ1 = 17,
    GTE_SZ3 = 19,
    GTE_RGB0 = 20,      /* the last three colors */
    GTE_RGB2 = 22,
    GTE_MAC0 = 24,      /* MAC0 to MAC3 */
    GTE_DATA_COUNT = 32
};

/* The commands, as the library and the game write them (the low 25 bits). */
#define GTE_RTPS 0x0180001u
#define GTE_RTPT 0x0280030u
#define GTE_NCLIP 0x1400006u
#define GTE_AVSZ3 0x158002Du
#define GTE_AVSZ4 0x168002Eu
#define GTE_NCCS 0x108041Bu
#define GTE_NCCT 0x118043Fu
#define GTE_NCDS 0x0E80413u
#define GTE_NCDT 0x0F80416u
#define GTE_DPCS 0x0780010u
#define GTE_SQR0 0x0A00428u
#define GTE_MVMVA_POINT 0x0480012u  /* rotation * V0 + translation */
#define GTE_MVMVA_VECTOR 0x0486012u /* rotation * V0 */

/* The bit of FLAG that tells of an error that the library looks at. */
#define GTE_FLAG_ERROR 0x80000000u

/* What the CPU reads from each register. The registers 15, 23, 28, 29, 30 and 31 have no
   use in the game, and the model does not have them. */
extern unsigned int gGteData[GTE_DATA_COUNT];

/* Set one data register (mtc2, lwc2). A register of 16 bits drops the high bits. */
void Gte_SetData(int number, unsigned int value);

/* Load a point in V0, V1 or V2. */
void Gte_LoadPoint(int number, const SVECTOR *point);

/* Do one command. A command that is not in the list above stops the program. */
void Gte_Command(unsigned int command);

/*
 * Only the renderer has this part (GPU_HAS_FINE_PICTURE, gpu.h). The PS1 drops the part of a pixel of each place on the
 * screen, and all decisions of the game use the full pixels. The model of the renderer keeps the parts too.
 *
 * gGteFinePlaces has the last three places as Gpu_FinePlace gives them. Psx_gte_stsxy keeps the parts of each place that
 * it stores, until Gte_ForgetParts. Gte_FindParts puts them on WORD, a place in a packet that comes from the place FROM.
 * All corners with the same place get the same parts, so no line opens between two neighbors.
 */
extern int gGteIsFine; /* LIBGS puts the parts in its packets. The renderer sets it */
extern unsigned int gGteFinePlaces[3];
void Gte_ForgetParts(void);
unsigned int Gte_FindParts(unsigned int from, unsigned int word);

/* FLAG, the control register 31. */
unsigned int Gte_Flag(void);

#endif
