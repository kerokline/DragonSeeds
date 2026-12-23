/*
 * LIBGTE: the control registers, and the functions of the camera and the lights.
 *
 * The behavior was read from the library code of the US exe. The JP code of these
 * objects is the same. The library reads two tables. The formulas here give all
 * their numbers (compared with the tables of the two discs), so the program needs
 * no table. picture_test.c compares the results with a record from the emulator.
 */
#include <math.h>

#include "libgte.h"
#include "platform.h"

int gGteControl[GTE_CONTROL_COUNT];

/* Two numbers of 16 bits in one register. */
static int Pair(int low, int high)
{
    return (int)(((unsigned int)high & 0xFFFF) << 16 | ((unsigned int)low & 0xFFFF));
}

void Gte_SetMatrix(int first, const MATRIX *matrix)
{
    gGteControl[first] = Pair(matrix->m[0][0], matrix->m[0][1]);
    gGteControl[first + 1] = Pair(matrix->m[0][2], matrix->m[1][0]);
    gGteControl[first + 2] = Pair(matrix->m[1][1], matrix->m[1][2]);
    gGteControl[first + 3] = Pair(matrix->m[2][0], matrix->m[2][1]);
    gGteControl[first + 4] = matrix->m[2][2];
}

/* The unit of the registers is 1/16 of the unit of a color. */
void Gte_SetBackColor(int r, int g, int b)
{
    gGteControl[GTE_BACK_COLOR] = r * 16;
    gGteControl[GTE_BACK_COLOR + 1] = g * 16;
    gGteControl[GTE_BACK_COLOR + 2] = b * 16;
}

void Psx_SetFarColor(int r, int g, int b)
{
    gGteControl[GTE_FAR_COLOR] = r * 16;
    gGteControl[GTE_FAR_COLOR + 1] = g * 16;
    gGteControl[GTE_FAR_COLOR + 2] = b * 16;
}

/* The registers have 16 bits after the point. */
void Gte_SetOffset(int x, int y)
{
    gGteControl[GTE_OFFSET_X] = (int)((unsigned int)x << 16);
    gGteControl[GTE_OFFSET_Y] = (int)((unsigned int)y << 16);
}

void Gte_Start(void)
{
    gGteControl[GTE_ZSF3] = 0x155;
    gGteControl[GTE_ZSF4] = 0x100;
    gGteControl[GTE_PROJECTION] = 1000;
    gGteControl[GTE_DQA] = -0x1062;
    gGteControl[GTE_DQB] = 0x1400000;
    Gte_SetOffset(0, 0);
}

static s16 Clamp16(long long value)
{
    return (s16)(value < -0x8000 ? -0x8000 : value > 0x7FFF ? 0x7FFF : value);
}

void Gte_MulMatrix(MATRIX *a, const MATRIX *b)
{
    MATRIX left = *a;
    int row, column;

    Gte_SetMatrix(GTE_ROTATION, &left);
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 3; column++) {
            long long sum = (long long)left.m[row][0] * b->m[0][column] + (long long)left.m[row][1] * b->m[1][column] +
                            (long long)left.m[row][2] * b->m[2][column];

            a->m[row][column] = Clamp16(sum >> 12);
        }
    }
}

/* The GTE multiplies numbers of 16 bits, so the library uses two parts of each
   number: the low 15 bits, and the bits above them. */
void Gte_ApplyMatrixLV(const MATRIX *matrix, int x, int y, int z, s32 result[3])
{
    int vector[3] = { x, y, z };
    s16 high[3], low[3];
    int i;

    for (i = 0; i < 3; i++) {
        unsigned int size = vector[i] < 0 ? 0u - (unsigned int)vector[i] : (unsigned int)vector[i];
        int sign = vector[i] < 0 ? -1 : 1;

        high[i] = (s16)(sign * (int)(size >> 15));
        low[i] = (s16)(sign * (int)(size & 0x7FFF));
    }
    Gte_SetMatrix(GTE_ROTATION, matrix);
    for (i = 0; i < 3; i++) {
        const s16 *row = matrix->m[i];
        long long highSum = (long long)row[0] * high[0] + (long long)row[1] * high[1] + (long long)row[2] * high[2];
        long long lowSum = (long long)row[0] * low[0] + (long long)row[1] * low[1] + (long long)row[2] * low[2];

        result[i] = (s32)((unsigned int)highSum * 8 + (unsigned int)(lowSum >> 12));
    }
}

/* 4096 * sin(ANGLE), to the nearest number. ANGLE is 0 to 1024. No result is
   nearer than 0.0005 to the middle of two numbers, so each host gives the same. */
static int QuarterSine(int angle)
{
    return (int)floor(4096.0 * sin(angle * (3.14159265358979323846 / 2048.0)) + 0.5);
}

int Psx_rsin(int angle)
{
    if (angle < 0) {
        return -Psx_rsin((int)((0u - (unsigned int)angle) & 0xFFF));
    }
    angle &= 0xFFF;
    if (angle > 2048) {
        return -Psx_rsin(angle - 2048);
    }
    return QuarterSine(angle <= 1024 ? angle : 2048 - angle);
}

int Psx_rcos(int angle)
{
    unsigned int size = angle < 0 ? 0u - (unsigned int)angle : (unsigned int)angle;

    return Psx_rsin((int)((size + 1024) & 0xFFF));
}

/* The largest number whose square is not more than VALUE. */
static unsigned int IntegerRoot(unsigned int value)
{
    unsigned int root = 0;
    unsigned int bit;

    for (bit = 1u << 15; bit != 0; bit >>= 1) {
        if ((root + bit) * (root + bit) <= value) {
            root += bit;
        }
    }
    return root;
}

/* The square root. The library uses 7 or 8 bits of VALUE, so the result is not
   the exact root. */
int Psx_SquareRoot0(int value)
{
    int zeros = 0; /* the count of the zero bits before the first one bit, made even */
    int index;

    if (value == 0) {
        return 0;
    }
    if (value < 0) {
        Platform_Stop("The game called SquareRoot0 with the negative number %d.", value);
    }
    while ((unsigned int)value >> (31 - zeros) == 0) {
        zeros++;
    }
    zeros &= ~1;
    index = zeros >= 24 ? value << (zeros - 24) : value >> (24 - zeros);
    return (int)((IntegerRoot((unsigned int)index << 18) << ((31 - zeros) >> 1)) >> 12);
}
