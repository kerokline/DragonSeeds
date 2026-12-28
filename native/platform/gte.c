/*
 * The model of the GTE, and the operations of include/gte.h.
 *
 * Written from psx-spx ("Geometry Transformation Engine (GTE)"). tools/native/gte_record.lua
 * records each command in the emulator with invented registers, and model_test.c compares
 * the results, with all flags.
 */
#include <string.h>

#include "gte.h"
#include "gpu.h"
#include "gte_model.h"
#include "libgte.h"
#include "platform.h"

unsigned int gGteData[GTE_DATA_COUNT];

/* The bits of FLAG. A bit for three numbers is the bit of the first one, and the other two
   are the next lower bits. */
#define FLAG_MAC_HIGH (1u << 30)
#define FLAG_MAC_LOW (1u << 27)
#define FLAG_IR (1u << 24)
#define FLAG_COLOR (1u << 21)
#define FLAG_DEPTH (1u << 18)
#define FLAG_DIVIDE (1u << 17)
#define FLAG_MAC0_HIGH (1u << 16)
#define FLAG_MAC0_LOW (1u << 15)
#define FLAG_SCREEN (1u << 14)
#define FLAG_IR0 (1u << 12)
#define FLAG_ERROR_BITS 0x7F87E000u

static unsigned int sFlag;

unsigned int Gte_Flag(void)
{
    return (unsigned int)gGteControl[GTE_FLAG];
}

/* ---- The registers ---- */

void Gte_SetData(int number, unsigned int value)
{
    switch (number) {
    case GTE_VZ0:
    case GTE_VZ0 + 2:
    case GTE_VZ0 + 4:
    case GTE_IR0:
    case GTE_IR0 + 1:
    case GTE_IR0 + 2:
    case GTE_IR0 + 3:
        value = (unsigned int)(int)(s16)value;
        break;
    case GTE_OTZ:
    case GTE_SZ0:
    case GTE_SZ0 + 1:
    case GTE_SZ0 + 2:
    case GTE_SZ3:
        value &= 0xFFFF;
        break;
    case 15:
    case 23:
    case 28:
    case 29:
    case 30:
    case 31:
        Platform_Stop("The program set the GTE register %d. The model does not have it.", number);
    default:
        break;
    }
    gGteData[number] = value;
}

void Gte_LoadPoint(int number, const SVECTOR *point)
{
    gGteData[number * 2] = (unsigned int)(u16)point->vx | (unsigned int)(u16)point->vy << 16;
    gGteData[number * 2 + 1] = (unsigned int)(int)point->vz;
}

static int Data(int number)
{
    return (int)gGteData[number];
}

/* The number INDEX of a matrix. Two numbers of 16 bits are in one register. */
static int Element(int matrix, int index)
{
    return (s16)((unsigned int)gGteControl[matrix + index / 2] >> index % 2 * 16);
}

/* ---- The limits ---- */

static int Limit(long long value, int low, int high, unsigned int flag)
{
    if (value < low || value > high) {
        sFlag |= flag;
        return value < low ? low : high;
    }
    return (int)value;
}

/* MAC1 to MAC3 add numbers of 44 bits. INDEX is 0 to 2. The bits above them go away. */
static long long Check44(int index, long long value)
{
    if (value > 0x7FFFFFFFFFFLL) {
        sFlag |= FLAG_MAC_HIGH >> index;
    }
    if (value < -0x80000000000LL) {
        sFlag |= FLAG_MAC_LOW >> index;
    }
    return ((value + 0x80000000000LL) & 0xFFFFFFFFFFFLL) - 0x80000000000LL;
}

/* MAC0 has 32 bits. The next step uses the full number. */
static long long SetMac0(long long value)
{
    if (value > 0x7FFFFFFFLL) {
        sFlag |= FLAG_MAC0_HIGH;
    }
    if (value < -0x80000000LL) {
        sFlag |= FLAG_MAC0_LOW;
    }
    gGteData[GTE_MAC0] = (unsigned int)value;
    return value;
}

/* Put VALUE in MAC1, MAC2 or MAC3, and in the same IR. With POSITIVE, IR is not below 0. */
static void SetMacAndIr(int index, long long value, int shift, int positive)
{
    int mac = (int)(unsigned int)(value >> shift);

    gGteData[GTE_MAC0 + 1 + index] = (unsigned int)mac;
    gGteData[GTE_IR0 + 1 + index] = (unsigned int)Limit(mac, positive ? 0 : -0x8000, 0x7FFF, FLAG_IR >> index);
}

/* The matrix MATRIX * VECTOR + the control registers ADD (none if it is negative). */
static void Transform(int matrix, const int vector[3], int add, int shift, int positive)
{
    int row, column;

    for (row = 0; row < 3; row++) {
        long long sum = add < 0 ? 0 : (long long)gGteControl[add + row] * 0x1000;

        for (column = 0; column < 3; column++) {
            sum = Check44(row, sum + (long long)Element(matrix, row * 3 + column) * vector[column]);
        }
        SetMacAndIr(row, sum, shift, positive);
    }
}

static void GetPoint(int number, int vector[3])
{
    vector[0] = (s16)gGteData[number * 2];
    vector[1] = (s16)(gGteData[number * 2] >> 16);
    vector[2] = Data(number * 2 + 1);
}

/* ---- The projection ---- */

/*
 * The distance of the screen divided by Z, with 16 bits after the point. The GTE has a
 * table of 257 first results and makes two steps from there (psx-spx, "GTE Division
 * Inaccuracy"). The formula gives the numbers of the table.
 */
static unsigned int Divide(unsigned int distance, unsigned int z)
{
    int shift = 0;
    unsigned int divisor;
    int first;
    long long factor;
    unsigned long long result;

    if (distance >= z * 2) {
        sFlag |= FLAG_DIVIDE;
        return 0x1FFFF;
    }
    while ((z << shift & 0x8000) == 0) {
        shift++;
    }
    divisor = z << shift;
    first = (int)(0x40000 / ((divisor - 0x7FC0) / 0x80 + 0x100) + 1) / 2 - 0x101;
    first = (first < 0 ? 0 : first) + 0x101;
    factor = (0x2000080 - (long long)divisor * first) >> 8;
    factor = (0x80 + factor * first) >> 8;
    result = ((unsigned long long)(distance << shift) * (unsigned long long)factor + 0x8000) >> 16;
    return result > 0x1FFFF ? 0x1FFFF : (unsigned int)result;
}

#ifdef GPU_HAS_FINE_PICTURE
int gGteIsFine;
unsigned int gGteFinePlaces[3];
static double sParts[2]; /* of the last place */

#define PART_SLOTS 2048 /* the floor of the arena has 484 points */
static struct {
    unsigned int isUsed, from;
    double parts[2];
} sPlaces[PART_SLOTS];

void Gte_ForgetParts(void)
{
    memset(sPlaces, 0, sizeof(sPlaces));
}

static unsigned int PartSlot(unsigned int from)
{
    unsigned int slot = from * 0x9E3779B9u >> 21, count;

    for (count = 0; sPlaces[slot].isUsed && sPlaces[slot].from != from; count++) {
        if (count == PART_SLOTS - 1) {
            Platform_Stop("The arena has more than %d places for the fine picture.", PART_SLOTS - 1);
        }
        slot = (slot + 1) % PART_SLOTS;
    }
    return slot;
}

static void KeepParts(unsigned int from)
{
    unsigned int slot = PartSlot(from);

    sPlaces[slot].isUsed = 1;
    sPlaces[slot].from = from;
    memcpy(sPlaces[slot].parts, sParts, sizeof(sParts));
}

unsigned int Gte_FindParts(unsigned int from, unsigned int word)
{
    unsigned int slot = PartSlot(from);

    return !sPlaces[slot].isUsed ? word
                                 : Gpu_FinePlace((s16)word + sPlaces[slot].parts[0], (s16)(word >> 16) + sPlaces[slot].parts[1]);
}
#endif

/* RTPS for one point. Only the last point gives IR0, the depth for the fog. */
static void Project(int number, int last)
{
    int vector[3];
    long long scale;
    int place[2];
    int i;

    GetPoint(number, vector);
    Transform(GTE_ROTATION, vector, GTE_TRANSLATION, 12, 0);

    memmove(&gGteData[GTE_SZ0], &gGteData[GTE_SZ0 + 1], 3 * sizeof(gGteData[0]));
    gGteData[GTE_SZ3] = (unsigned int)Limit(Data(GTE_MAC0 + 3), 0, 0xFFFF, FLAG_DEPTH);
    scale = Divide((unsigned int)gGteControl[GTE_PROJECTION] & 0xFFFF, gGteData[GTE_SZ3]);
    for (i = 0; i < 2; i++) {
        long long sum = SetMac0(gGteControl[GTE_OFFSET_X + i] + scale * Data(GTE_IR0 + 1 + i));

        place[i] = Limit(sum >> 16, -0x400, 0x3FF, FLAG_SCREEN >> i);
#ifdef GPU_HAS_FINE_PICTURE
        /* 31/32 is the largest part of a pixel in a command. */
        sParts[i] = place[i] != sum >> 16 ? 0 : (double)((sum & 0xFFFF) >> 11) / 32;
#endif
    }
    gGteData[GTE_SXY0] = gGteData[GTE_SXY0 + 1];
    gGteData[GTE_SXY0 + 1] = gGteData[GTE_SXY2];
    gGteData[GTE_SXY2] = ((unsigned int)place[0] & 0xFFFF) | (unsigned int)place[1] << 16;
#ifdef GPU_HAS_FINE_PICTURE
    gGteFinePlaces[0] = gGteFinePlaces[1];
    gGteFinePlaces[1] = gGteFinePlaces[2];
    gGteFinePlaces[2] = Gpu_FinePlace(place[0] + sParts[0], place[1] + sParts[1]);
#endif
    if (last) {
        long long fog = SetMac0(gGteControl[GTE_DQB] + scale * (s16)gGteControl[GTE_DQA]);

        gGteData[GTE_IR0] = (unsigned int)Limit(fog >> 12, 0, 0x1000, FLAG_IR0);
    }
}

/* Two times the area of the last three places. It is above 0 if they turn to the right. */
static void Clip(void)
{
    long long x[3], y[3];
    int i;

    for (i = 0; i < 3; i++) {
        x[i] = (s16)gGteData[GTE_SXY0 + i];
        y[i] = (s16)(gGteData[GTE_SXY0 + i] >> 16);
    }
    SetMac0(x[0] * (y[1] - y[2]) + x[1] * (y[2] - y[0]) + x[2] * (y[0] - y[1]));
}

/* The mean depth of the last COUNT points, for the ordering table. */
static void MeanDepth(int count, int scale)
{
    long long sum = 0;
    int i;

    for (i = 0; i < count; i++) {
        sum += gGteData[GTE_SZ3 - i];
    }
    gGteData[GTE_OTZ] = (unsigned int)Limit(SetMac0((s16)gGteControl[scale] * sum) >> 12, 0, 0xFFFF, FLAG_DEPTH);
}

/* ---- The colors ---- */

/* Add the color of MAC1 to MAC3 to the last three colors. */
static void PushColor(void)
{
    unsigned int color = gGteData[GTE_RGBC] & 0xFF000000;
    int i;

    for (i = 0; i < 3; i++) {
        color |= (unsigned int)Limit(Data(GTE_MAC0 + 1 + i) >> 4, 0, 0xFF, FLAG_COLOR >> i) << i * 8;
    }
    gGteData[GTE_RGB0] = gGteData[GTE_RGB0 + 1];
    gGteData[GTE_RGB0 + 1] = gGteData[GTE_RGB2];
    gGteData[GTE_RGB2] = color;
}

/* Mix the color BASE with the far color. IR0 gives the part of the far color. */
static void MixFarColor(const long long base[3], int shift, int positive)
{
    int i;

    for (i = 0; i < 3; i++) {
        long long far = (long long)gGteControl[GTE_FAR_COLOR + i] * 0x1000;

        SetMacAndIr(i, Check44(i, far - base[i]), shift, 0);
        SetMacAndIr(i, Check44(i, base[i] + (long long)Data(GTE_IR0 + 1 + i) * Data(GTE_IR0)), shift, positive);
    }
}

/* The color of a surface: the light on the normal V<NUMBER>, times RGBC. */
static void LightColor(int number, int fog, int shift, int positive)
{
    int vector[3];
    long long color[3];
    int i;

    GetPoint(number, vector);
    Transform(GTE_LIGHT, vector, -1, shift, positive);
    for (i = 0; i < 3; i++) {
        vector[i] = Data(GTE_IR0 + 1 + i);
    }
    Transform(GTE_LIGHT_COLOR, vector, GTE_BACK_COLOR, shift, positive);
    for (i = 0; i < 3; i++) {
        color[i] = (long long)(gGteData[GTE_RGBC] >> i * 8 & 0xFF) * Data(GTE_IR0 + 1 + i) * 0x10;
    }
    if (fog) {
        MixFarColor(color, shift, positive);
    } else {
        for (i = 0; i < 3; i++) {
            SetMacAndIr(i, color[i], shift, positive);
        }
    }
    PushColor();
}

static void MixPacketColor(int shift, int positive)
{
    long long color[3];
    int i;

    for (i = 0; i < 3; i++) {
        color[i] = (long long)(gGteData[GTE_RGBC] >> i * 8 & 0xFF) * 0x10000;
    }
    MixFarColor(color, shift, positive);
    PushColor();
}

static void Square(int shift, int positive)
{
    int i;

    for (i = 0; i < 3; i++) {
        SetMacAndIr(i, (long long)Data(GTE_IR0 + 1 + i) * Data(GTE_IR0 + 1 + i), shift, positive);
    }
}

/* ---- The commands ---- */

void Gte_Command(unsigned int command)
{
    int shift = command >> 19 & 1 ? 12 : 0;
    int positive = command >> 10 & 1;
    int vector[3];
    int i;

    sFlag = 0;
    switch (command) {
    case GTE_RTPS:
        Project(0, 1);
        break;
    case GTE_RTPT:
        for (i = 0; i < 3; i++) {
            Project(i, i == 2);
        }
        break;
    case GTE_NCLIP:
        Clip();
        break;
    case GTE_AVSZ3:
        MeanDepth(3, GTE_ZSF3);
        break;
    case GTE_AVSZ4:
        MeanDepth(4, GTE_ZSF4);
        break;
    case GTE_NCCS:
    case GTE_NCDS:
        LightColor(0, command == GTE_NCDS, shift, positive);
        break;
    case GTE_NCCT:
    case GTE_NCDT:
        for (i = 0; i < 3; i++) {
            LightColor(i, command == GTE_NCDT, shift, positive);
        }
        break;
    case GTE_DPCS:
        MixPacketColor(shift, positive);
        break;
    case GTE_SQR0:
        Square(shift, positive);
        break;
    case GTE_MVMVA_POINT:
    case GTE_MVMVA_VECTOR:
        GetPoint(0, vector);
        Transform(GTE_ROTATION, vector, command == GTE_MVMVA_POINT ? GTE_TRANSLATION : -1, shift, positive);
        break;
    default:
        Platform_Stop("The program sent the command 0x%07X to the GTE. The model does not have it.", command);
    }
    if (sFlag & FLAG_ERROR_BITS) {
        sFlag |= GTE_FLAG_ERROR;
    }
    gGteControl[GTE_FLAG] = (int)sFlag;
}

/* ---- The operations of the game ---- */

/* The game gives places in packets and in the scratchpad, with 4 bytes for each number. */
static void Store(void *place, int offset, unsigned int value)
{
    memcpy((char *)place + offset, &value, sizeof(value));
}

/* Copy a point of 8 bytes: it can be a part of another type. */
static void Load(int number, const void *place)
{
    SVECTOR point;

    memcpy(&point, place, sizeof(point));
    Gte_LoadPoint(number, &point);
}

void Psx_gte_ldv0(const void *r0)
{
    Load(0, r0);
}

void Psx_gte_ldv1(const void *r0)
{
    Load(1, r0);
}

void Psx_gte_ldv2(const void *r0)
{
    Load(2, r0);
}

void Psx_gte_ldv3c(const void *r0)
{
    int i;

    for (i = 0; i < 3; i++) {
        Load(i, (const char *)r0 + i * 8);
    }
}

void Psx_gte_rtps(void)
{
    Gte_Command(GTE_RTPS);
}

void Psx_gte_rtpt(void)
{
    Gte_Command(GTE_RTPT);
}

void Psx_gte_avsz3(void)
{
    Gte_Command(GTE_AVSZ3);
}

void Psx_gte_stsxy(void *r0)
{
    Store(r0, 0, gGteData[GTE_SXY2]);
#ifdef GPU_HAS_FINE_PICTURE
    KeepParts(gGteData[GTE_SXY2]);
#endif
}

void Psx_gte_stsxy0(void *r0)
{
    Store(r0, 0, gGteData[GTE_SXY0]);
}

/* Store the three places, with STEP bytes from one to the next. */
static void StorePlaces(void *place, int first, int step)
{
    int i;

    for (i = 0; i < 3; i++) {
        Store(place, first + i * step, gGteData[GTE_SXY0 + i]);
    }
}

void Psx_gte_stsxy3c(void *r0)
{
    StorePlaces(r0, 0, 4);
}

void Psx_gte_stsxy3_ft4(void *r0)
{
    StorePlaces(r0, 8, 8);
}

void Psx_gte_stsxy3_gt3(void *r0)
{
    StorePlaces(r0, 8, 12);
}

void Psx_gte_stsz(void *r0)
{
    Store(r0, 0, gGteData[GTE_SZ3]);
}

void Psx_gte_stsz3c(void *r0)
{
    int i;

    for (i = 0; i < 3; i++) {
        Store(r0, i * 4, gGteData[GTE_SZ1 + i]);
    }
}

void Psx_gte_stszotz(void *r0)
{
    Store(r0, 0, gGteData[GTE_SZ3] >> 2);
}

void Psx_gte_stdp(void *r0)
{
    Store(r0, 0, gGteData[GTE_IR0]);
}
