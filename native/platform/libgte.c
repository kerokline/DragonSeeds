/*
 * LIBGTE: the control registers, and the functions of the camera, the lights and the points.
 *
 * The behavior was read from the library code of the US exe. The JP code of these
 * objects is the same. The library reads two tables. The formulas here give all
 * their numbers (compared with the tables of the two discs), so the program needs
 * no table. picture_test.c compares the results with a record from the emulator.
 */
#include <math.h>
#include <string.h>

#include "gte_model.h"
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

/* ---- The matrices of an object ---- */

/* A * B / 4096. The PS1 drops the bits above 32. */
static int Times(int a, int b)
{
    return (int)((unsigned int)a * (unsigned int)b) >> 12;
}

/* Each product loses its low bits before the next step, as in the library. */
MATRIX *Psx_RotMatrix(SVECTOR *rotation, MATRIX *matrix)
{
    int sx = Psx_rsin(rotation->vx), cx = Psx_rcos(rotation->vx);
    int sy = Psx_rsin(rotation->vy), cy = Psx_rcos(rotation->vy);
    int sz = Psx_rsin(rotation->vz), cz = Psx_rcos(rotation->vz);
    int a = Times(cz, -sy), b = Times(sz, -sy);

    matrix->m[0][0] = (s16)Times(cz, cy);
    matrix->m[0][1] = (s16)(-(sz * cy) >> 12);
    matrix->m[0][2] = (s16)sy;
    matrix->m[1][0] = (s16)(Times(sz, cx) - Times(a, sx));
    matrix->m[1][1] = (s16)(Times(cz, cx) + Times(b, sx));
    matrix->m[1][2] = (s16)(-(cy * sx) >> 12);
    matrix->m[2][0] = (s16)(Times(sz, sx) + Times(a, cx));
    matrix->m[2][1] = (s16)(Times(cz, sx) - Times(b, cx));
    matrix->m[2][2] = (s16)Times(cy, cx);
    return matrix;
}

MATRIX *Psx_ScaleMatrix(MATRIX *matrix, VECTOR *scale)
{
    int row;

    for (row = 0; row < 3; row++) {
        matrix->m[row][0] = (s16)Times(matrix->m[row][0], scale->vx);
        matrix->m[row][1] = (s16)Times(matrix->m[row][1], scale->vy);
        matrix->m[row][2] = (s16)Times(matrix->m[row][2], scale->vz);
    }
    return matrix;
}

MATRIX *Psx_TransMatrix(MATRIX *matrix, VECTOR *place)
{
    matrix->t[0] = place->vx;
    matrix->t[1] = place->vy;
    matrix->t[2] = place->vz;
    return matrix;
}

void Psx_SetRotMatrix(MATRIX *matrix)
{
    Gte_SetMatrix(GTE_ROTATION, matrix);
}

void Psx_SetTransMatrix(MATRIX *matrix)
{
    int i;

    for (i = 0; i < 3; i++) {
        gGteControl[GTE_TRANSLATION + i] = matrix->t[i];
    }
}

/* A matrix that turns about y, then x, then z. */
MATRIX *Psx_RotMatrixYXZ(SVECTOR *rotation, MATRIX *matrix)
{
    int sx = Psx_rsin(rotation->vx), cx = Psx_rcos(rotation->vx);
    int sy = Psx_rsin(rotation->vy), cy = Psx_rcos(rotation->vy);
    int sz = Psx_rsin(rotation->vz), cz = Psx_rcos(rotation->vz);
    int a = Times(sy, sx), b = Times(cy, sx);

    matrix->m[0][0] = (s16)(Times(cy, cz) + Times(a, sz));
    matrix->m[0][1] = (s16)(Times(a, cz) - Times(cy, sz));
    matrix->m[0][2] = (s16)Times(sy, cx);
    matrix->m[1][0] = (s16)Times(sz, cx);
    matrix->m[1][1] = (s16)Times(cz, cx);
    matrix->m[1][2] = (s16)-sx;
    matrix->m[2][0] = (s16)(Times(b, sz) - Times(sy, cz));
    matrix->m[2][1] = (s16)(Times(sy, sz) + Times(b, cz));
    matrix->m[2][2] = (s16)Times(cy, cx);
    return matrix;
}

/* A matrix that turns about z, then y, then x. */
MATRIX *Psx_RotMatrixZYX(SVECTOR *rotation, MATRIX *matrix)
{
    int sx = Psx_rsin(rotation->vx), cx = Psx_rcos(rotation->vx);
    int sy = Psx_rsin(rotation->vy), cy = Psx_rcos(rotation->vy);
    int sz = Psx_rsin(rotation->vz), cz = Psx_rcos(rotation->vz);
    int a = Times(sx, sy), b = Times(sy, cx);

    matrix->m[0][0] = (s16)Times(cy, cz);
    matrix->m[0][1] = (s16)(Times(a, cz) - Times(sz, cx));
    matrix->m[0][2] = (s16)(Times(b, cz) + Times(sx, sz));
    matrix->m[1][0] = (s16)Times(sz, cy);
    matrix->m[1][1] = (s16)(Times(a, sz) + Times(cx, cz));
    matrix->m[1][2] = (s16)(Times(b, sz) - Times(sx, cz));
    matrix->m[2][0] = (s16)-sy;
    matrix->m[2][1] = (s16)Times(sx, cy);
    matrix->m[2][2] = (s16)Times(cx, cy);
    return matrix;
}

/* ---- The points ---- */

/* The three numbers MAC1 to MAC3. The member PAD does not change. */
static void StoreMac(VECTOR *result)
{
    result->vx = (s32)gGteData[GTE_MAC0 + 1];
    result->vy = (s32)gGteData[GTE_MAC0 + 2];
    result->vz = (s32)gGteData[GTE_MAC0 + 3];
}

VECTOR *Psx_ApplyMatrix(MATRIX *matrix, SVECTOR *point, VECTOR *result)
{
    Gte_SetMatrix(GTE_ROTATION, matrix);
    Gte_LoadPoint(0, point);
    Gte_Command(GTE_MVMVA_VECTOR);
    StoreMac(result);
    return result;
}

void Psx_RotTrans(SVECTOR *point, VECTOR *result, s32 *flag)
{
    Gte_LoadPoint(0, point);
    Gte_Command(GTE_MVMVA_POINT);
    StoreMac(result);
    *flag = (s32)Gte_Flag();
}

VECTOR *Psx_Square0(VECTOR *vector, VECTOR *result)
{
    Gte_SetData(GTE_IR0 + 1, (unsigned int)vector->vx);
    Gte_SetData(GTE_IR0 + 2, (unsigned int)vector->vy);
    Gte_SetData(GTE_IR0 + 3, (unsigned int)vector->vz);
    Gte_Command(GTE_SQR0);
    StoreMac(result);
    return result;
}

unsigned int Gte_Project(const SVECTOR *point)
{
    Gte_LoadPoint(0, point);
    Gte_Command(GTE_RTPS);
    return gGteData[GTE_SXY2];
}

/* ---- The angle of a point ---- */

/* The angle whose tangent is INDEX / 1024, 0 to 512. The library has a table, and this
   formula gives its 1,025 numbers on the two discs. No result is nearer than 0.0008 to the
   middle of two numbers, so each host gives the same. */
static int ArcTangent(int index)
{
    return (int)floor(atan((index + 0.375) / 1024.0) * (2048.0 / 3.14159265358979323846) + 0.5);
}

/* SMALL / LARGE, with 10 bits after the point. A large number loses its low bits. */
static int Ratio(int small, int large)
{
    if ((small & 0x7FE00000) != 0) {
        return small / (large >> 10);
    }
    if (large == 0) {
        Platform_Stop("The game called ratan2 with a number that has no angle.");
    }
    return (int)((unsigned int)small << 10) / large;
}

int Psx_ratan2(int y, int x)
{
    int left = x < 0, below = y < 0;
    int angle;

    if (left) {
        x = (int)(0u - (unsigned int)x);
    }
    if (below) {
        y = (int)(0u - (unsigned int)y);
    }
    if (x == 0 && y == 0) {
        return 0;
    }
    angle = y < x ? ArcTangent(Ratio(y, x)) : 1024 - ArcTangent(Ratio(x, y));
    if (left) {
        angle = 2048 - angle;
    }
    return below ? -angle : angle;
}

/* ---- The fog ---- */

/* The registers do not change if FAR is less than 100 above NEAR. */
void Psx_SetFogNearFar(int near, int far, int distance)
{
    int range = (int)((unsigned int)far - (unsigned int)near);
    int slope;

    if (range < 100) {
        return;
    }
    if (distance == 0) {
        Platform_Stop("The game called SetFogNearFar with the distance 0.");
    }
    slope = (int)((0u - (unsigned int)near) * (unsigned int)far) / range;
    gGteControl[GTE_DQA] = Clamp16((int)((unsigned int)slope << 8) / distance);
    gGteControl[GTE_DQB] = (int)((unsigned int)((int)((unsigned int)far << 12) / range) << 12);
}

void Psx_DpqColor(const void *color, int part, void *result)
{
    unsigned int word;

    memcpy(&word, color, sizeof(word));
    Gte_SetData(GTE_RGBC, word);
    Gte_SetData(GTE_IR0, (unsigned int)part);
    Gte_Command(GTE_DPCS);
    memcpy(result, &gGteData[GTE_RGB2], sizeof(word));
}
