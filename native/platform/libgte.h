#ifndef LIBGTE_H
#define LIBGTE_H
/*
 * The control registers of the GTE, and the functions of LIBGTE that other parts
 * of the platform layer call. A number is the number of the register on the PS1.
 *
 * The commands of the GTE and its data registers are in gte_model.h. Gte_MulMatrix and
 * Gte_ApplyMatrixLV do the work of the commands in C, and they give the same bits. They do
 * not change the data registers and FLAG: no code reads these after them.
 */
#include "psyq.h"

enum {
    GTE_ROTATION = 0,       /* 5 registers: a matrix of 3 x 3 numbers of 16 bits */
    GTE_TRANSLATION = 5,    /* 3 registers */
    GTE_LIGHT = 8,          /* 5 registers */
    GTE_BACK_COLOR = 13,    /* 3 registers */
    GTE_LIGHT_COLOR = 16,   /* 5 registers */
    GTE_FAR_COLOR = 21,     /* 3 registers */
    GTE_OFFSET_X = 24,
    GTE_OFFSET_Y = 25,
    GTE_PROJECTION = 26,
    GTE_DQA = 27,
    GTE_DQB = 28,
    GTE_ZSF3 = 29,
    GTE_ZSF4 = 30,
    GTE_FLAG = 31,
    GTE_CONTROL_COUNT = 32
};
extern int gGteControl[GTE_CONTROL_COUNT];

/* InitGeom, and the functions that set one group of the registers. */
void Gte_Start(void);
void Gte_SetMatrix(int first, const MATRIX *matrix);
void Gte_SetBackColor(int r, int g, int b);
void Gte_SetOffset(int x, int y);

/* A = A * B. The translation does not change. */
void Gte_MulMatrix(MATRIX *a, const MATRIX *b);

/* RESULT = MATRIX * (X, Y, Z), with 32-bit numbers (ApplyMatrixLV). */
void Gte_ApplyMatrixLV(const MATRIX *matrix, int x, int y, int z, s32 result[3]);

/* The full circle is 4096, and the number 1.0 is 4096. */
int Psx_rsin(int angle);
int Psx_rcos(int angle);

/* The point (VX, VY, VZ) on the screen, with the matrix and the projection of the
   registers (RTPS). The result has x in the low 16 bits and y in the high ones. */
unsigned int Gte_Project(const SVECTOR *point);

/* The angles of ROTATION turn about x, y and z. The translation does not change. */
MATRIX *Psx_RotMatrix(SVECTOR *rotation, MATRIX *matrix);
MATRIX *Psx_ScaleMatrix(MATRIX *matrix, VECTOR *scale);
MATRIX *Psx_TransMatrix(MATRIX *matrix, VECTOR *place);
void Psx_SetRotMatrix(MATRIX *matrix);
void Psx_SetTransMatrix(MATRIX *matrix);

MATRIX *Psx_RotMatrixYXZ(SVECTOR *rotation, MATRIX *matrix);
MATRIX *Psx_RotMatrixZYX(SVECTOR *rotation, MATRIX *matrix);

/* RESULT = the matrix * POINT. ApplyMatrix sets the matrix of the registers first. RotTrans
   uses the one that is there, and adds the translation. FLAG gets the flags of the GTE. */
VECTOR *Psx_ApplyMatrix(MATRIX *matrix, SVECTOR *point, VECTOR *result);
void Psx_RotTrans(SVECTOR *point, VECTOR *result, s32 *flag);

/* RESULT = the squares of the three numbers. Only the low 16 bits of each one count. */
VECTOR *Psx_Square0(VECTOR *vector, VECTOR *result);

/* The angle of the point (X, Y). */
int Psx_ratan2(int y, int x);

/* The fog starts at the distance NEAR and hides all at the distance FAR. */
void Psx_SetFogNearFar(int near, int far, int distance);

/* RESULT = COLOR, mixed with the far color. PART is 0 to 4096. The two are 4 bytes. */
void Psx_DpqColor(const void *color, int part, void *result);

int Psx_SquareRoot0(int value);
void Psx_SetFarColor(int r, int g, int b);

#endif
