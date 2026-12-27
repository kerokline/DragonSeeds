/*
 * The smooth battles (native/platform/smooth_battle.h, and include/smooth.h for the game C).
 *
 * For each picture, this file records the camera, the place of each model of the fighters and the effects,
 * the packet of each part of an effect, and the numbers that move the arena. After the game drew the
 * picture, it takes the packets of the models and the arena out of the list, draws these again halfway
 * from the picture before, and puts the new packets at the same places of the list. A part of an effect
 * keeps its packet: only the corners and the colors change, to those halfway. The bar of a hit and the
 * boxes of the flash and the fade are parts too.
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "data_load.h"
#include "gpu.h"
#include "gs_state.h"
#include "gte_model.h"
#include "libgpu.h"
#include "libgte.h"
#include "overlay.h"
#include "platform.h"
#include "ps1_addr.h"
#include "psyq.h"
#include "smooth.h"
#include "smooth_battle.h"
#include "wide_select.h"

void Psx_GsSetLsMatrix(MATRIX *matrix);
void Psx_GsSetLightMatrix(MATRIX *matrix);
void Psx_GsSortObject4(GsDOBJ2 *object, GsOT *table, int shift, u32 *work);

/* A larger step of the camera in one picture is a cut: there is nothing between the two. */
#define CUT_COSINE 0.94     /* of the angle: 20 degrees */
#define CUT_DISTANCE 900.0  /* the camera is about 3500 from the fighters */
/* A larger step of a model is a new place, and not a movement. */
#define JUMP_DISTANCE 1500.0

#define MODELS_MAX 256
#define PARTS_MAX 4096
#define PART_WORDS_MAX 13 /* of a POLY_GT4 */
#define BETWEEN_MAX 2
#define RANGES_MAX 64
#define ARENA_PARTS_MAX 4
#define PACKET_BYTES 0x20000 /* gPacketAreas has 0x14820 for all of a picture */
#define NODES_MAX 0x8000

typedef struct {
    const GsDOBJ2 *key;
    int isEffect; /* an effect uses the objects of the fighter again */
    GsDOBJ2 object;
    MATRIX world;
    GsOT *table;
    int shift;
} Model;

/* A packet of an effect, a sprite or a box. */
typedef struct {
    int effect, fighter, number;
    int placeAge, age;
    int isBar;
    unsigned int *packet;
    unsigned int words[PART_WORDS_MAX];
} Part;

typedef struct {
    int yaw, target[2], scroll[2];
    MATRIX ground;
} ArenaPlace;

typedef struct {
    int isGood;    /* the game drew a battle in this picture */
    int isCleared; /* 0 in an evade: the game draws on an old picture */
    int buffer;
    GsState gs;
    int control[GTE_CONTROL_COUNT];
    Model models[MODELS_MAX];
    int modelCount;
    Part effects[PARTS_MAX];
    int effectCount;
    void (*parts[ARENA_PARTS_MAX])(void);
    int partCount;
    SmoothArena arena;
    ArenaPlace place;
    /* The packets of these parts: from the first byte to the byte after the last one. */
    struct {
        const u8 *start, *end;
    } ranges[RANGES_MAX];
    int rangeCount;
} Record;

static Record sRecords[2];
static Record *sNow = &sRecords[0], *sBefore = &sRecords[1];
static const u8 *sModelStart;
static int sIsEffect;
static int sEffect, sFighter, sPlaceAge;

/* The VRAM before the game drew the picture of an evade. */
static unsigned short sOldVram[GPU_VRAM_HEIGHT][GPU_VRAM_WIDTH];
static unsigned short sOldSides[GPU_VRAM_HEIGHT][2 * GPU_SIDE_MAX];

static DisplayPicture sPictures[BETWEEN_MAX];
static GpuDisplay sShown; /* the display when the program made the picture */
static int sPictureCount;
static int sFrames; /* the vertical blanks after the last picture of the game */

/* ---- The record of a picture ---- */

static void AddRange(const u8 *start, const u8 *end)
{
    if (start == end) {
        return;
    }
    if (sNow->rangeCount == RANGES_MAX) {
        Platform_Stop("A battle has more than %d parts of packets for the smooth picture.", RANGES_MAX);
    }
    sNow->ranges[sNow->rangeCount].start = start;
    sNow->ranges[sNow->rangeCount].end = end;
    sNow->rangeCount++;
}

static void PacketAdded(void *packet)
{
    AddRange(packet, (const u8 *)packet + 1);
}

static void KeepLibrary(void)
{
    sNow->gs = gGs;
    memcpy(sNow->control, gGteControl, sizeof(sNow->control));
    sNow->buffer = gActiveBuffer;
}

static int sIsOn;

void Smooth_Frame(int isCleared)
{
    if (!sIsOn) {
        return;
    }
    sNow->isGood = 1;
    sNow->isCleared = isCleared;
    sNow->modelCount = 0;
    sNow->effectCount = 0;
    sNow->partCount = 0;
    sNow->rangeCount = 0;
    KeepLibrary();
}

void Smooth_DrawArena(void (*draw)(void), const SmoothArena *arena)
{
    const u8 *start = GsOUT_PACKET_P;
    int i;

    if (!sIsOn || !sNow->isGood) {
        draw();
        return;
    }
    if (sNow->partCount == ARENA_PARTS_MAX) {
        Platform_Stop("A battle has more than %d parts of the arena for the smooth picture.", ARENA_PARTS_MAX);
    }
    sNow->parts[sNow->partCount++] = draw;
    sNow->arena = *arena;
    sNow->place.yaw = *arena->yaw;
    sNow->place.ground = arena->ground->coord;
    for (i = 0; i < 2; i++) {
        sNow->place.target[i] = *arena->target[i];
    }
    LibGpu_SetPacketListener(PacketAdded);
    draw();
    LibGpu_SetPacketListener(NULL);
    AddRange(start, GsOUT_PACKET_P);
    for (i = 0; i < 2; i++) {
        sNow->place.scroll[i] = *arena->scroll[i];
    }
}

static void ObjectDrawn(const GsDOBJ2 *object, GsOT *table, int shift)
{
    Model *model = &sNow->models[sNow->modelCount];

    if (sNow->modelCount == MODELS_MAX) {
        Platform_Stop("A battle has more than %d models for the smooth picture.", MODELS_MAX);
    }
    sNow->modelCount++;
    model->key = object;
    model->isEffect = sIsEffect;
    model->object = *object;
    model->world = object->coord2->workm; /* GsGetLw made it immediately before */
    model->table = table;
    model->shift = shift;
}

void Smooth_Models(int isOn, int isEffect)
{
    if (!sIsOn || !sNow->isGood) {
        return;
    }
    if (isOn) {
        if (!isEffect) {
            KeepLibrary();
        }
        sIsEffect = isEffect;
        sModelStart = GsOUT_PACKET_P;
    } else {
        AddRange(sModelStart, GsOUT_PACKET_P);
    }
    Gs_SetObjectListener(isOn ? ObjectDrawn : NULL);
}

void Smooth_Place(int effect, int fighter, int age)
{
    sEffect = effect;
    sFighter = fighter;
    sPlaceAge = age;
}

void Smooth_Part(void *packet, int number, int age)
{
    Part *part = &sNow->effects[sNow->effectCount];

    if (!sIsOn || !sNow->isGood) {
        return;
    }
    if (sNow->effectCount == PARTS_MAX) {
        Platform_Stop("The effects of a battle have more than %d parts for the smooth picture.", PARTS_MAX);
    }
    sNow->effectCount++;
    part->effect = sEffect;
    part->fighter = sFighter;
    part->placeAge = sPlaceAge;
    part->number = number;
    part->age = age;
    part->isBar = 0;
    part->packet = packet != NULL ? packet : (void *)GsOUT_PACKET_P;
}

void Smooth_Sprite(const GsSPRITE *sprite, int number, int age, int isBar)
{
    if (!sIsOn || !sNow->isGood || sprite->w == 0 || sprite->h == 0) {
        return;
    }
    Smooth_Part(NULL, number, age);
    sNow->effects[sNow->effectCount - 1].isBar = isBar;
}

/* The game writes the packets again two pictures later. */
static void KeepParts(void)
{
    int i;

    for (i = 0; i < sNow->effectCount; i++) {
        Part *part = &sNow->effects[i];
        unsigned int count = *part->packet >> 24;

        if (count == 0 || count >= PART_WORDS_MAX) {
            Platform_Stop("A part of the effect %d has a packet of %u words.", part->effect, count);
        }
        memcpy(part->words, part->packet, (count + 1) * sizeof(part->words[0]));
    }
}

/* ---- Between two places ---- */

/* The part of the way from the picture before to this one: one half, or one third and two thirds. */
static double sPart;

static double Between(double a, double b)
{
    return a + (b - a) * sPart;
}

/* The turn of a matrix, with no scale. The result is 0 if the matrix is not a turn and a scale. */
static int Split(const MATRIX *matrix, double turn[3][3], double scale[3])
{
    int i, j, k;

    for (j = 0; j < 3; j++) {
        scale[j] = 0;
        for (i = 0; i < 3; i++) {
            turn[i][j] = matrix->m[i][j] / 4096.0;
            scale[j] += turn[i][j] * turn[i][j];
        }
        scale[j] = sqrt(scale[j]);
        if (scale[j] < 0.01) {
            return 0;
        }
        for (i = 0; i < 3; i++) {
            turn[i][j] /= scale[j];
        }
    }
    for (j = 0; j < 3; j++) {
        k = (j + 1) % 3;
        if (fabs(turn[0][j] * turn[0][k] + turn[1][j] * turn[1][k] + turn[2][j] * turn[2][k]) > 0.05) {
            return 0;
        }
    }
    return 1;
}

/*
 * The turn that is nearest to MATRIX. Each step takes a part of its scale away. The result is 0 if the
 * matrix is too far from a turn.
 */
static int NearestTurn(double matrix[3][3])
{
    int i, j, step;

    for (step = 0; step < 6; step++) {
        double other[3][3], size;

        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
                other[i][j] = matrix[(i + 1) % 3][(j + 1) % 3] * matrix[(i + 2) % 3][(j + 2) % 3] -
                              matrix[(i + 1) % 3][(j + 2) % 3] * matrix[(i + 2) % 3][(j + 1) % 3];
            }
        }
        size = matrix[0][0] * other[0][0] + matrix[0][1] * other[0][1] + matrix[0][2] * other[0][2];
        if (size < 0.1) {
            return 0;
        }
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
                matrix[i][j] = (matrix[i][j] + other[i][j] / size) / 2;
            }
        }
    }
    return 1;
}

static s16 Number16(double value)
{
    return (s16)lrint(value < -32768 ? -32768 : value > 32767 ? 32767 : value);
}

/*
 * The turn and the scale of OUT are between those of A and B. Its place does not change. The mean of two
 * turns is the turn between them, but smaller. The matrices of the game are not exact turns, and OUT keeps the mean of
 * their errors: so OUT is equal to A and B if these are equal, and a part with no movement stays still.
 */
static void MeanMatrix(const MATRIX *a, const MATRIX *b, MATRIX *out)
{
    double turnA[3][3], turnB[3][3], scaleA[3], scaleB[3], turn[3][3];
    int i, j;
    int isTurn = Split(a, turnA, scaleA) & Split(b, turnB, scaleB);

    for (i = 0; i < 3 && isTurn; i++) {
        for (j = 0; j < 3; j++) {
            turn[i][j] = Between(turnA[i][j], turnB[i][j]);
        }
    }
    if (isTurn && !(NearestTurn(turnA) && NearestTurn(turnB) && NearestTurn(turn))) {
        memcpy(out->m, b->m, sizeof(out->m));
        return;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            double mean = Between(a->m[i][j], b->m[i][j]);

            if (isTurn) {
                mean += (turn[i][j] * Between(scaleA[j], scaleB[j]) - Between(turnA[i][j] * scaleA[j], turnB[i][j] * scaleB[j])) * 4096;
            }
            out->m[i][j] = Number16(mean);
        }
    }
}

static double Distance(const double a[3], const double b[3])
{
    return sqrt((a[0] - b[0]) * (a[0] - b[0]) + (a[1] - b[1]) * (a[1] - b[1]) + (a[2] - b[2]) * (a[2] - b[2]));
}

/* A model that has a new place stays as it is in B. */
static void MeanWorld(const MATRIX *a, const MATRIX *b, MATRIX *out)
{
    double placeA[3], placeB[3];
    int i;

    for (i = 0; i < 3; i++) {
        placeA[i] = a->t[i];
        placeB[i] = b->t[i];
    }
    *out = *b;
    if (Distance(placeA, placeB) > JUMP_DISTANCE) {
        return;
    }
    MeanMatrix(a, b, out);
    for (i = 0; i < 3; i++) {
        out->t[i] = (s32)lrint(Between(placeA[i], placeB[i]));
    }
}

/* The place of the camera of a view. */
static void ViewPlace(const MATRIX *view, double place[3])
{
    int i, j;

    for (j = 0; j < 3; j++) {
        place[j] = 0;
        for (i = 0; i < 3; i++) {
            place[j] -= view->m[i][j] / 4096.0 * view->t[i];
        }
    }
}

/* The result is 0 for a cut. */
static int MeanView(const MATRIX *a, const MATRIX *b, MATRIX *out)
{
    double placeA[3], placeB[3], cosine = -1;
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            cosine += a->m[i][j] / 4096.0 * (b->m[i][j] / 4096.0);
        }
    }
    ViewPlace(a, placeA);
    ViewPlace(b, placeB);
    if (cosine / 2 < CUT_COSINE || Distance(placeA, placeB) > CUT_DISTANCE) {
        return 0;
    }
    MeanMatrix(a, b, out);
    /* The mean of the errors stays, as in MeanMatrix. */
    for (i = 0; i < 3; i++) {
        double sum = Between(a->t[i], b->t[i]);

        for (j = 0; j < 3; j++) {
            sum += (Between(a->m[i][j] * placeA[j], b->m[i][j] * placeB[j]) - out->m[i][j] * Between(placeA[j], placeB[j])) / 4096.0;
        }
        out->t[i] = (s32)lrint(sum);
    }
    return 1;
}

/* A and B can go around the end of 32 bits. */
static int MeanNumber(int a, int b)
{
    return (int)((unsigned int)a + (unsigned int)(int)((int)((unsigned int)b - (unsigned int)a) * sPart));
}

static int MeanAngle(int a, int b)
{
    return (a + (int)((((b - a + 0x800) & 0xFFF) - 0x800) * sPart)) & 0xFFF;
}

/* ---- The objects of the game ---- */

typedef struct {
    void *place;
    size_t size;
} Object;

static Object *sObjects;
static size_t sObjectCount, sObjectBytes;
static u8 *sObjectCopy;

static void AddObjects(const DataTable *const *tables, size_t count, int fill)
{
    size_t i, j;

    for (i = 0; i < count; i++) {
        for (j = 0; j < tables[i]->object_count; j++) {
            const DataObject *object = &tables[i]->objects[j];

            if (object->fill != fill || (strcmp(object->image, "exe") != 0 && strcmp(object->image, "vs") != 0)) {
                continue;
            }
            if (sObjects != NULL) {
                sObjects[sObjectCount].place = object->address;
                sObjects[sObjectCount].size = object->type->size;
            }
            sObjectCount++;
            sObjectBytes += object->type->size;
        }
    }
}

static void AddAllObjects(void)
{
    sObjectCount = 0;
    sObjectBytes = 0;
    AddObjects(gGame->tables, gGame->table_count, 1);
    AddObjects(gGame->bss_tables, gGame->bss_table_count, 0);
}

/* The functions of the arena write to objects of the game. The packets are objects too. */
static void KeepObjects(int isBack)
{
    u8 *copy;
    size_t i;

    if (sObjects == NULL) {
        AddAllObjects();
        sObjects = malloc(sObjectCount * sizeof(*sObjects));
        sObjectCopy = malloc(sObjectBytes);
        if (sObjects == NULL || sObjectCopy == NULL) {
            Platform_Stop("There is not sufficient memory for the smooth battles.");
        }
        AddAllObjects();
    }
    copy = sObjectCopy;
    for (i = 0; i < sObjectCount; i++) {
        if (isBack) {
            memcpy(sObjects[i].place, copy, sObjects[i].size);
        } else {
            memcpy(copy, sObjects[i].place, sObjects[i].size);
        }
        copy += sObjects[i].size;
    }
}

/* ---- The list of the packets ---- */

static unsigned int *sNodes[NODES_MAX]; /* the list with no packet of the record */
static u8 sHadPart[NODES_MAX];          /* packets of the record came after this one */
static int sNodeCount;

static unsigned int *NextNode(const unsigned int *node)
{
    unsigned int link = PACKET_LINK(*node);
    unsigned int *next = link == PS1_LINK_END ? NULL : Ps1_LinkTarget(link);

    if (next == NULL && link != PS1_LINK_END) {
        Platform_Stop("A packet of the ordering table has the link 0. The list has no end.");
    }
    return next;
}

static void Join(unsigned int *node, unsigned int *next)
{
    PACKET_SET_LINK(*node, next == NULL ? PS1_LINK_END : PS1_LINK(next));
}

static int IsInRecord(const unsigned int *node)
{
    const u8 *place = (const u8 *)node;
    int i;

    for (i = 0; i < sNow->rangeCount; i++) {
        if (place >= sNow->ranges[i].start && place < sNow->ranges[i].end) {
            return 1;
        }
    }
    return 0;
}

static void TakePartsOut(const GsOT *table)
{
    unsigned int *node = (unsigned int *)(void *)table->tag;

    sNodeCount = 0;
    for (; node != NULL; node = NextNode(node)) {
        if (sNodeCount != 0 && IsInRecord(node)) {
            sHadPart[sNodeCount - 1] = 1;
            continue;
        }
        if (sNodeCount == NODES_MAX) {
            Platform_Stop("The ordering table of a battle has more than %d packets.", NODES_MAX);
        }
        sNodes[sNodeCount] = node;
        sHadPart[sNodeCount++] = 0;
    }
    for (int i = 0; i < sNodeCount; i++) {
        Join(sNodes[i], i + 1 < sNodeCount ? sNodes[i + 1] : NULL);
    }
}

/*
 * The new packets come immediately after the entry of the table, before all others. The GPU draws the
 * packets of one entry in the order of the list, so put them where the old ones were. With no old ones
 * in the entry, they go to its end: the game drew the effects after the models.
 */
static void PutPartsInPlace(void)
{
    int entry, end;

    /* An entry has no words. */
    for (entry = 0; entry < sNodeCount; entry = end) {
        unsigned int *old = NULL, *first, *last, *node;
        int at;

        for (end = entry + 1; end < sNodeCount && *sNodes[end] >> 24 != 0; end++) {
        }
        old = entry + 1 < sNodeCount ? sNodes[entry + 1] : NULL;
        first = NextNode(sNodes[entry]);
        if (first == old) {
            continue;
        }
        for (last = first; (node = NextNode(last)) != old; last = node) {
        }
        for (at = entry; at < end - 1 && !sHadPart[at]; at++) {
        }
        Join(sNodes[entry], old);
        Join(last, at + 1 < sNodeCount ? sNodes[at + 1] : NULL);
        Join(sNodes[at], first);
    }
}

/* ---- The picture between two pictures ---- */

static void DrawArenaBetween(const MATRIX *view)
{
    const SmoothArena *arena = &sNow->arena;
    const ArenaPlace *a = &sBefore->place, *b = &sNow->place;
    int i;

    /* The strips move by the turn of the camera from LASTYAW. Here they are at their place before the
       call. In the arena 2, the call moves the near strip by a quarter of a pixel more. */
    for (i = 0; i < 2; i++) {
        *arena->target[i] = MeanNumber(a->target[i], b->target[i]);
    }
    MeanWorld(&a->ground, &b->ground, &arena->ground->coord);
    arena->ground->flg = 0;
    for (i = 0; i < sNow->partCount; i++) {
        *arena->yaw = MeanAngle(a->yaw, b->yaw);
        *arena->lastYaw = *arena->yaw;
        *arena->scroll[0] = MeanNumber(a->scroll[0], b->scroll[0]);
        *arena->scroll[1] = MeanNumber(a->scroll[1], b->scroll[1]);
        gGs.view = *view;
        sNow->parts[i]();
    }
}

/*
 * The places on the screen are between the two, but the depth of each primitive is that of the picture N. The
 * effects are those of N too. With a depth between the two, a fighter could go in front of an effect that is
 * behind it in N - 1 and in N, or the opposite.
 */
static void DrawModelsBetween(const MATRIX *view)
{
    int i, j;

    for (i = 0; i < sNow->modelCount; i++) {
        Model *model = &sNow->models[i];
        MATRIX world = model->world, screen, later;

        for (j = 0; j < sBefore->modelCount; j++) {
            if (sBefore->models[j].key == model->key && sBefore->models[j].isEffect == model->isEffect) {
                MeanWorld(&sBefore->models[j].world, &model->world, &world);
                break;
            }
        }
        Gs_Combine(view, &world, &screen);
        Gs_Combine(&sNow->gs.view, &model->world, &later);
        Psx_GsSetLightMatrix(&world);
        Psx_GsSetLsMatrix(&screen);
        Gs_SetDepthMatrix(&later, &screen);
        Psx_GsSortObject4(&model->object, model->table, model->shift, NULL);
        Gs_SetDepthMatrix(NULL, NULL);
    }
}

/* The colors of two words, with the code of B. */
static unsigned int MeanColor(unsigned int a, unsigned int b)
{
    unsigned int color = b & 0xFF000000;
    int shift;

    for (shift = 0; shift < 24; shift += 8) {
        color |= (unsigned int)lrint(Between(a >> shift & 0xFF, b >> shift & 0xFF)) << shift;
    }
    return color;
}

static unsigned int MeanCorner(unsigned int a, unsigned int b)
{
    int x = (int)lrint(Between((s16)a, (s16)b)), y = (int)lrint(Between((s16)(a >> 16), (s16)(b >> 16)));

    return ((unsigned int)y & 0xFFFF) << 16 | ((unsigned int)x & 0xFFFF);
}

/* The part of the picture before that PART was. */
static const Part *PartBefore(const Part *part)
{
    static int next; /* the game draws the parts in the same order, so the search starts at the one after the last */
    int i;

    for (i = 0; i < sBefore->effectCount; i++) {
        const Part *other = &sBefore->effects[(next + i) % sBefore->effectCount];

        if (other->number == part->number && other->effect == part->effect && other->fighter == part->fighter) {
            next = (next + i + 1) % sBefore->effectCount;
            return other->age <= part->age && other->placeAge <= part->placeAge ? other : NULL;
        }
    }
    return NULL;
}

/* A column at the end of a bar that has only a part of the color of the bar. */
typedef struct {
    int x, y, height, from;
    double part;
} BarEnd;

#define BAR_ENDS_MAX 8
static BarEnd sBarEnds[BAR_ENDS_MAX];
static int sBarEndCount;

static void AddBarEnd(int x, int y, int height, int from, double part)
{
    if (part < 0.001) {
        return;
    }
    if (sBarEndCount == BAR_ENDS_MAX) {
        Platform_Stop("A battle has more than %d ends of bars for the smooth picture.", BAR_ENDS_MAX);
    }
    sBarEnds[sBarEndCount++] = (BarEnd){ x, y, height, from, part };
}

/* PLACE and SIZE are the two words of the sprite in the picture. A bar moves by one column in a picture of the
   game, so halfway its end is at a part of a column. MixBarEnds draws that column. */
static void MoveBar(const unsigned int *a, const unsigned int *b, unsigned int *place, unsigned int *size)
{
    double left = Between((s16)a[0], (s16)b[0]);
    double right = Between((s16)a[0] + (s16)a[2], (s16)b[0] + (s16)b[2]);
    int first = (int)ceil(left - 0.001), end = (int)floor(right + 0.001);
    int y = (s16)(b[0] >> 16), height = (s16)(b[2] >> 16);

    if (end <= first) {
        return;
    }
    *place = (b[0] & 0xFFFF0000) | ((unsigned int)first & 0xFFFF);
    *size = (b[2] & 0xFFFF0000) | (unsigned int)(end - first);
    AddBarEnd(first - 1, y, height, first, first - left);
    AddBarEnd(end, y, height, end - 1, right - end);
}

static void MixBarEnds(void)
{
    int i;

    for (i = 0; i < sBarEndCount; i++) {
        const BarEnd *end = &sBarEnds[i];

        Gpu_MixColumn(end->x, end->y, end->height, end->from, end->part);
    }
}

/* The packets of the library for a sprite and for a box start with the word of the mode. */
static int IsRectangle(const Part *part)
{
    return part->words[1] >> 24 == 0xE1;
}

static void MoveRectangle(const Part *part, const Part *before)
{
    const unsigned int *a = before->words, *b = part->words;

    /* The same way to mix, and the same form. */
    if (a[0] >> 24 != b[0] >> 24 || a[1] != b[1] || (a[2] ^ b[2]) >> 24 != 0) {
        return;
    }
    part->packet[2] = MeanColor(a[2], b[2]);
    if (part->isBar) {
        MoveBar(&a[3], &b[3], &part->packet[3], &part->packet[5]);
    } else {
        part->packet[3] = MeanCorner(a[3], b[3]);
    }
}

/* The picture on a part is that of the picture N. */
static void MoveParts(void)
{
    int i, corner;

    sBarEndCount = 0;
    for (i = 0; i < sNow->effectCount; i++) {
        const Part *part = &sNow->effects[i], *before = PartBefore(part);
        unsigned int code = part->words[1] >> 24;
        int at = 1;

        if (before != NULL && IsRectangle(part)) {
            if (IsRectangle(before)) {
                MoveRectangle(part, before);
            }
            continue;
        }
        /* The same form: triangle or quad, one color or more, with a picture or not. */
        if (before == NULL || ((before->words[1] >> 24 ^ code) & 0xFC) != 0) {
            continue;
        }
        for (corner = 0; corner < (code & 8 ? 4 : 3); corner++) {
            if (corner == 0 || code & 0x10) {
                part->packet[at] = MeanColor(before->words[at], part->words[at]);
                at++;
            }
            part->packet[at] = MeanCorner(before->words[at], part->words[at]);
            at += code & 4 ? 2 : 1;
        }
    }
}

static void PutPartsBack(void)
{
    int i;

    for (i = 0; i < sNow->effectCount; i++) {
        const Part *part = &sNow->effects[i];

        memcpy(&part->packet[1], &part->words[1], (part->words[0] >> 24) * sizeof(part->words[0]));
    }
}

static void MakePicture(const GsOT *table, DisplayPicture *picture)
{
    static u8 packets[PACKET_BYTES] __attribute__((aligned(8)));
    static GsState gs;
    int control[GTE_CONTROL_COUNT];
    unsigned int data[sizeof(gGteData) / sizeof(gGteData[0])];
    s16 buffer = gActiveBuffer;
    u8 *next = GsOUT_PACKET_P;
    MATRIX view;
    unsigned int link = Ps1_NextLink();

    if (!MeanView(&sBefore->gs.view, &sNow->gs.view, &view)) {
        return;
    }
    KeepObjects(0);
    gs = gGs;
    memcpy(control, gGteControl, sizeof(control));
    memcpy(data, gGteData, sizeof(data));

    /* The packet of GsSortClear is in GGS, and it is in the list. */
    MoveParts();
    TakePartsOut(table);
    memcpy(&sNow->gs.clear, &gGs.clear, sizeof(gGs.clear));
    gGs = sNow->gs;
    memcpy(gGteControl, sNow->control, sizeof(control));
    gActiveBuffer = (s16)sNow->buffer;
    GsOUT_PACKET_P = packets;
    DrawArenaBetween(&view);
    DrawModelsBetween(&view);
    if (GsOUT_PACKET_P > packets + sizeof(packets)) {
        Platform_Stop("The smooth picture has more packets than its memory can hold.");
    }
    PutPartsInPlace();

    Gpu_Save();
    if (!sNow->isCleared) {
        memcpy(gGpuVram, sOldVram, sizeof(sOldVram));
        memcpy(gGpuSides, sOldSides, sizeof(sOldSides));
    }
    /* The list needs the settings that GsSwapDispBuff sent, for example with no dither. */
    LibGpu_PutDrawEnv(&GsDRAWENV);
    LibGpu_DrawOTag(table->tag);
    MixBarEnds();
    /* GsSwapDispBuff came before GsDrawOt, so the list draws in the buffer that is active now. */
    Gpu_Control(0x05000000u | ((unsigned int)PSDBASEY[buffer] & 0x3FF) << 10 | ((unsigned int)PSDBASEX[buffer] & 0x3FF));
    Display_ReadWide(picture, Wide_PictureColumns());
    Gpu_PutBack();

    gGs = gs;
    memcpy(gGteControl, control, sizeof(control));
    memcpy(gGteData, data, sizeof(data));
    gActiveBuffer = buffer;
    GsOUT_PACKET_P = next;
    PutPartsBack();
    KeepObjects(1);
    Ps1_ForgetLinks(link);
    sPictureCount++;
}

static void PictureStarts(void)
{
    if (sNow->isGood && !sNow->isCleared) {
        memcpy(sOldVram, gGpuVram, sizeof(sOldVram));
        memcpy(sOldSides, gGpuSides, sizeof(sOldSides));
    }
}

/* The game drew a picture, and the screen shows the one before from now on. */
static void PictureDrawn(const GsOT *table)
{
    Record *record = sBefore;

    sFrames = 0;
    sPictureCount = 0;
    sShown = *Gpu_GetDisplay();
    if (sNow->isGood) {
        KeepParts();
    }
    if (sNow->isGood && sBefore->isGood) {
        int count = sNow->isCleared ? 1 : BETWEEN_MAX, i;

        for (i = 0; i < count; i++) {
            sPart = (i + 1.0) / (count + 1);
            MakePicture(table, &sPictures[i]);
        }
    }
    sBefore = sNow;
    sNow = record;
    sNow->isGood = 0;
}

void Smooth_Start(void)
{
    sIsOn = 1;
    Gs_SetDrawListeners(PictureStarts, PictureDrawn);
}

void Smooth_NextFrame(void)
{
    sFrames++;
}

const DisplayPicture *Smooth_LastPicture(int number)
{
    const char *image = Overlay_Current();

    /* The game can change the screen with no new picture, for a load or a movie. */
    return number < sPictureCount && image != NULL && strcmp(image, "vs") == 0 &&
                   memcmp(&sShown, Gpu_GetDisplay(), sizeof(sShown)) == 0
               ? &sPictures[number] : NULL;
}

const DisplayPicture *Smooth_Picture(void)
{
    /* The picture of the game has the first vertical blank. The last one stays if the game is late. */
    int number = sFrames - 2;

    return number >= 0 && sPictureCount > 0 ? Smooth_LastPicture(number < sPictureCount ? number : sPictureCount - 1) : NULL;
}
