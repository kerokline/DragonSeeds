/*
 * The renderer (renderer.h).
 *
 * It loads the record of the picture N in its own library and its own GPU. The list there has no packet of the
 * models and the arena, and the renderer draws these at their place between N - 1 and N. It puts the new packets at
 * the same places of the list. A part of an effect keeps its packet: only the corners and the colors change. The
 * bar of a hit and the boxes of the flash and the fade are parts too.
 *
 * A record with a scale of more than 1 gives a fine picture (Gpu_StartFine). There, a part, a model and the floor of the
 * arena can be at a part of a pixel. The renderer draws the picture N there too, because the screen must show each part
 * at its exact place in all pictures. A scene with no battle needs this for 60 pictures a second: most of its parts move
 * by one pixel or less in a step of the game.
 *
 * The build gives this file the names of render_names.h.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "arena_render.h"
#include "gte_model.h"
#include "libgpu.h"
#include "ps1_addr.h"
#include "renderer.h"
#include "wide.h"

void Psx_GsSetLsMatrix(MATRIX *matrix);
void Psx_GsSetLightMatrix(MATRIX *matrix);
void Psx_GsSortObject4(GsDOBJ2 *object, GsOT *table, int shift, u32 *work);
int Psx_ResetCallback(void);

/* A larger step of the camera in one picture is a cut: there is nothing between the two. */
#define CUT_COSINE 0.94     /* of the angle: 20 degrees */
#define CUT_DISTANCE 900.0  /* the camera is about 3500 from the fighters */
/* A larger step of a model is a new place, and not a movement. */
#define JUMP_DISTANCE 1500.0

/* A larger step of the picture on a sprite (SMOOTH_PAN) is another part of the picture, and not a movement. */
#define PAN_MAX 16
/* The same for a sprite of a scene. The fastest one moves by 12 pixels. */
#define SPRITE_MAX 40

#define PACKET_BYTES 0x20000 /* gPacketAreas has 0x14820 for all of a picture */

static const FrameRecord *sBefore, *sNow;

/* LIBGPU calls it for a reset. The renderer has no interrupts, and it never resets its GPU. */
int Psx_ResetCallback(void)
{
    Platform_Stop("The renderer called ResetCallback.");
}

/* 1 if parts and models of BEFORE can be those of NOW. */
static int IsSameKind(void)
{
    return sBefore->isGood && sBefore->isScene == sNow->isScene;
}

/* The columns at each side for the code of the arena (wide.h). */
int Wide_Columns(void)
{
    return sNow->columns;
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

/* ---- The list of the packets ---- */

static unsigned int sWords[RECORD_WORDS_MAX];
static GsOT_TAG sEntries[RECORD_ENTRIES_MAX];
static GsOT sTables[RECORD_TABLES_MAX];
static unsigned int *sNodes[RECORD_NODES_MAX];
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

/* Make the list of the record again, with places in the memory of the renderer. */
static void LoadList(void)
{
    int i;

    memcpy(sWords, sNow->words, sNow->wordCount * sizeof(sWords[0]));
    for (i = 0; i < sNow->tableCount; i++) {
        sTables[i] = sNow->tables[i].table;
        sTables[i].org = &sEntries[sNow->tables[i].first];
        sTables[i].tag = NULL;
    }
    /* The game can draw in a table that is not in the list. No list has these entries. */
    for (i = 0; i < sNow->entryCount; i++) {
        *(unsigned int *)(void *)&sEntries[i] = PS1_LINK_END;
    }
    sNodeCount = sNow->nodeCount;
    for (i = 0; i < sNodeCount; i++) {
        const RecordNode *node = &sNow->nodes[i];

        sNodes[i] = node->table < 0 ? &sWords[node->first]
                                    : (unsigned int *)(void *)&sTables[node->table].org[node->entry];
        *sNodes[i] = sWords[node->first];
    }
    for (i = 0; i < sNodeCount; i++) {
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
        for (at = entry; at < end - 1 && !sNow->nodes[at].hadPart; at++) {
        }
        Join(sNodes[entry], old);
        Join(last, at + 1 < sNodeCount ? sNodes[at + 1] : NULL);
        Join(sNodes[at], first);
    }
}

/* ---- The picture between two pictures ---- */

static void DrawArenaBetween(const MATRIX *view)
{
    const ArenaRenderer *renderer = sNow->isJp ? &render_jp_gArenaRenderer : &render_us_gArenaRenderer;
    const SmoothArena *arena = &renderer->moves;
    const ArenaPlace *a = &sBefore->arenaPlace, *b = &sNow->arenaPlace;
    const GsOT *tables[ARENA_TABLE_COUNT];
    int i;

    if (sNow->arenaCallCount == 0) {
        return;
    }
    for (i = 0; i < ARENA_TABLE_COUNT; i++) {
        tables[i] = &sTables[sNow->arenaTables[i]];
    }
    renderer->load(&sNow->arena, sNow->buffer, tables);
    /* The strips move by the turn of the camera from LASTYAW. Here they are at their place before the
       call. In the arena 2, the call moves the near strip by a quarter of a pixel more. */
    for (i = 0; i < 2; i++) {
        *arena->target[i] = MeanNumber(a->target[i], b->target[i]);
    }
    MeanWorld(&a->ground, &b->ground, &arena->ground->coord);
    arena->ground->flg = 0;
    for (i = 0; i < sNow->arenaCallCount; i++) {
        *arena->yaw = MeanAngle(a->yaw, b->yaw);
        *arena->lastYaw = *arena->yaw;
        *arena->scroll[0] = MeanNumber(a->scroll[0], b->scroll[0]);
        *arena->scroll[1] = MeanNumber(a->scroll[1], b->scroll[1]);
        gGs.view = *view;
        renderer->draw[sNow->arenaCalls[i]]();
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
        const RecordModel *model = &sNow->models[i];
        MATRIX world = model->world, screen, later;
        GsDOBJ2 object;

        for (j = 0; j < sBefore->modelCount && IsSameKind(); j++) {
            if (sBefore->models[j].key == model->key && sBefore->models[j].isEffect == model->isEffect) {
                MeanWorld(&sBefore->models[j].world, &model->world, &world);
                break;
            }
        }
        Gs_Combine(view, &world, &screen);
        Gs_Combine(&sNow->gs.view, &model->world, &later);
        if (sNow->isScene) {
            memcpy(&gGteControl[GTE_LIGHT], model->light, sizeof(model->light));
        } else {
            Psx_GsSetLightMatrix(&world);
        }
        Psx_GsSetLsMatrix(&screen);
        Gs_SetDepthMatrix(&later, &screen);
        memset(&object, 0, sizeof(object));
        object.attribute = model->attribute;
        object.tmd = Ps1_FindAddress(model->tmd);
        Psx_GsSortObject4(&object, &sTables[model->table], model->shift, NULL);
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

/* The corner NUMBER of PART, which is in WORD. */
static void ExactCorner(const RecordPart *part, int number, unsigned int word, double place[2])
{
    /* A packet of a scaled sprite with its full size is a rectangle. Its place is that of the corner 0. */
    place[0] = part->isScaled ? part->corner[number][0] : (s16)word + part->x;
    place[1] = part->isScaled ? part->corner[number][1] : (s16)(word >> 16) + part->y;
}

/* The words A of BEFORE and B of PART are the corner NUMBER. */
static unsigned int MoveCorner(const RecordPart *before, const RecordPart *part, int number, unsigned int a, unsigned int b)
{
    double from[2], to[2];

    if (sNow->scale == 1) {
        return MeanCorner(a, b);
    }
    ExactCorner(before, number, a, from);
    ExactCorner(part, number, b, to);
    return Gpu_FinePlace(Between(from[0], to[0]), Between(from[1], to[1]));
}

/* The part of the picture before that PART was. The game draws the parts in the same order, so the search starts at
   NEXT, the one after the last. */
static const RecordPart *PartBefore(const RecordPart *part, int *next)
{
    int i;

    for (i = 0; i < sBefore->partCount && IsSameKind(); i++) {
        int at = (*next + i) % sBefore->partCount;
        const RecordPart *other = &sBefore->parts[at];

        if (other->number == part->number && other->effect == part->effect && other->fighter == part->fighter) {
            *next = (at + 1) % sBefore->partCount;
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

/* WORD is the place of a corner. */
static unsigned int MoveWord(unsigned int word, int x, int y)
{
    return ((word >> 16) + (unsigned int)y) << 16 | ((word + (unsigned int)x) & 0xFFFF);
}

/* The packets of the library for a sprite and for a box start with the word of the mode. */
static int IsRectangle(const RecordPart *part)
{
    return part->words[1] >> 24 == 0xE1;
}

static int TextureStep(unsigned int a, unsigned int b)
{
    return (int)((b - a + 0x80) & 0xFF) - 0x80;
}

/*
 * The picture on the sprite moves, and the edges of the sprite are at the edges of the screen or at another sprite.
 * The larger one of the two sprites, moved with the picture, has all of the picture that shows between them.
 */
static void MovePan(const RecordPart *part, const RecordPart *before, unsigned int *packet)
{
    const unsigned int *a = before->words, *b = part->words;
    int x = (s16)b[3] - (s16)a[3] - TextureStep(a[4], b[4]);
    int y = (s16)(b[3] >> 16) - (s16)(a[3] >> 16) - TextureStep(a[4] >> 8, b[4] >> 8);
    double way;

    if (sPart == 1 || abs(x) > PAN_MAX || abs(y) > PAN_MAX || (a[4] ^ b[4]) >> 16 != 0) {
        return;
    }
    way = sPart - 1;
    if ((a[5] >> 16) * (a[5] & 0xFFFF) > (b[5] >> 16) * (b[5] & 0xFFFF)) {
        way = sPart;
        b = a;
    }
    packet[3] = Gpu_FinePlace((s16)b[3] + x * way, (s16)(b[3] >> 16) + y * way);
    packet[4] = b[4];
    packet[5] = b[5];
}

static void MoveRectangle(const RecordPart *part, const RecordPart *before, unsigned int *packet)
{
    const unsigned int *a = before->words, *b = part->words;

    /* The same way to mix, and the same form. */
    if (a[0] >> 24 != b[0] >> 24 || a[1] != b[1] || (a[2] ^ b[2]) >> 24 != 0) {
        return;
    }
    if (sNow->isScene && (abs((s16)a[3] - (s16)b[3]) > SPRITE_MAX || abs((s16)(a[3] >> 16) - (s16)(b[3] >> 16)) > SPRITE_MAX)) {
        before = part;
        a = b;
    }
    if (part->kind == SMOOTH_IS_BOX) {
        packet[3] = MoveCorner(before, part, 0, a[3], b[3]);
        packet[4] = MeanCorner(a[4], b[4]);
        return;
    }
    packet[2] = MeanColor(a[2], b[2]);
    if (part->kind == SMOOTH_IS_BAR) {
        MoveBar(&a[3], &b[3], &packet[3], &packet[5]);
    } else if (part->kind == SMOOTH_IS_PAN) {
        MovePan(part, before, packet);
    } else {
        packet[3] = MoveCorner(before, part, 0, a[3], b[3]);
    }
}

/*
 * PART belongs to a thing (SMOOTH_GROUP, SMOOTH_SLIDE). Put in OUT the same part at its place in the picture before: it moved as the
 * thing did, also if that picture does not have this part. OWN is the part there, or null. The color of a sprite starts
 * from that of OWN. The result is 0 if the thing is new or its step is large.
 */
static int GroupBefore(const RecordPart *part, const RecordPart *own, RecordPart *out)
{
    unsigned int code = part->words[1] >> 24;
    int i, x, y, at, corner;

    for (i = 0; i < sBefore->partCount && IsSameKind(); i++) {
        const RecordPart *other = &sBefore->parts[i];

        if (other->isGroup && other->isSlide == part->isSlide && other->effect == part->effect && other->fighter == part->fighter) {
            break;
        }
    }
    if (i == sBefore->partCount || !IsSameKind()) {
        return 0;
    }
    x = sBefore->parts[i].groupX - part->groupX;
    y = sBefore->parts[i].groupY - part->groupY;
    if (abs(x) > SPRITE_MAX || abs(y) > SPRITE_MAX) {
        return 0;
    }
    *out = *part;
    if (IsRectangle(part)) {
        out->words[3] = MoveWord(part->words[3], x, y);
        if (own != NULL && IsRectangle(own) && own->words[2] >> 24 == part->words[2] >> 24) {
            out->words[2] = own->words[2];
        }
        return 1;
    }
    for (corner = 0, at = 2; corner < (code & 8 ? 4 : 3); corner++) {
        out->words[at] = MoveWord(part->words[at], x, y);
        out->corner[corner][0] += x;
        out->corner[corner][1] += y;
        at += 1 + (code & 4 ? 1 : 0) + (code & 0x10 ? 1 : 0);
    }
    return 1;
}

/* The picture on a part is that of the picture N. */
static void MoveParts(void)
{
    unsigned int none[PART_WORDS_MAX]; /* for a part that is not in the list */
    int next = 0, i, corner;

    sBarEndCount = 0;
    for (i = 0; i < sNow->partCount; i++) {
        const RecordPart *part = &sNow->parts[i], *before = part->isSlide ? NULL : PartBefore(part, &next);
        unsigned int *packet = part->node < 0 ? none : sNodes[part->node];
        unsigned int code = part->words[1] >> 24;
        int at = 1;
        RecordPart moved;

        if (part->isGroup) {
            before = GroupBefore(part, before, &moved) ? &moved : NULL;
        }
        if (sNow->isScene && (before == NULL || IsRectangle(before) != IsRectangle(part))) {
            before = part; /* with no movement, but at its exact place */
        }
        if (before != NULL && IsRectangle(part)) {
            if (IsRectangle(before)) {
                MoveRectangle(part, before, packet);
            }
            continue;
        }
        /* The same form: triangle or quad, one color or more, with a picture or not. */
        if (before == NULL || ((before->words[1] >> 24 ^ code) & 0xFC) != 0) {
            continue;
        }
        for (corner = 0; corner < (code & 8 ? 4 : 3); corner++) {
            if (corner == 0 || code & 0x10) {
                packet[at] = MeanColor(before->words[at], part->words[at]);
                at++;
            }
            packet[at] = MoveCorner(before, part, corner, before->words[at], part->words[at]);
            at += code & 4 ? 2 : 1;
        }
    }
}

static void LoadGpu(void)
{
    memcpy(gGpuVram, sNow->vram, sizeof(sNow->vram));
    memcpy(gGpuSides, sNow->sides, sizeof(sNow->sides));
    if (sNow->gpu.showsKept) {
        Gpu_SetKeptSides((unsigned short(*)[2 * GPU_SIDE_MAX])sNow->kept, sNow->gpu.keptSides);
    }
    Gpu_SetSettings(&sNow->gpu);
}

static void LoadLibrary(void)
{
    static unsigned int ram; /* the record of the models in RAM. The renderer does not change them */

    if (ram != sNow->number) {
        ram = sNow->number;
        Ps1_SetRam(sNow->ram);
    }
    gGs = sNow->gs;
    memcpy(gGteControl, sNow->control, sizeof(gGteControl));
    gActiveBuffer = (s16)sNow->buffer;
}

void Renderer_SetRunner(GpuRunner runner)
{
    Gpu_SetRunner(runner);
}

void Renderer_SetDrawer(const GpuFineDrawer *drawer)
{
    Gpu_SetFineDrawer(drawer);
}

/* The fine pictures of the last two whole pictures, one for each place in the VRAM, and one for a picture between two others. */
#define BETWEEN_BUFFER 2
static unsigned int sWholeNumber[2]; /* the records that they are from, or 0 */
static int sWholeScale;
static const GpuFineDrawer *sWholeDrawer;

/* ---- The capture (renderer.h) ---- */

static FILE *sCapture;
static unsigned int sCaptureWords[CAPTURE_WORDS_MAX];
static unsigned int sCaptureCount;
static CaptureHeader sCaptureHeader;
static int sIsCaptured;

static void CaptureWord(int port, unsigned int word)
{
    if (port == 0 && sCaptureCount < CAPTURE_WORDS_MAX) {
        sCaptureWords[sCaptureCount++] = word;
    }
}

static void StartCapture(int from)
{
    /* One picture has 2 MB. Take some of them, and all of an evade. */
    sIsCaptured = sCapture != NULL && sPart == 1 && (sNow->number % 16 == 0 || !sNow->isCleared);
    if (!sIsCaptured) {
        return;
    }
    memset(&sCaptureHeader, 0, sizeof(sCaptureHeader));
    memcpy(sCaptureHeader.mark, CAPTURE_MARK, sizeof(sCaptureHeader.mark));
    Gpu_GetSettings(&sCaptureHeader.settings);
    sCaptureHeader.line = sNow->drawing.clip.y;
    sCaptureHeader.isBlack = from == GPU_FINE_BLACK;
    sCaptureHeader.isScene = sNow->isScene;
    sCaptureHeader.number = sNow->number;
    sCaptureCount = 0;
    Gpu_SetListener(CaptureWord);
}

static void EndCapture(void)
{
    if (!sIsCaptured) {
        return;
    }
    Gpu_SetListener(NULL);
    sCaptureHeader.wordCount = sCaptureCount;
    if (sCaptureCount == CAPTURE_WORDS_MAX || fwrite(&sCaptureHeader, sizeof(sCaptureHeader), 1, sCapture) != 1 ||
        fwrite(sNow->vram, sizeof(sNow->vram), 1, sCapture) != 1 || fwrite(sNow->sides, sizeof(sNow->sides), 1, sCapture) != 1 ||
        fwrite(sNow->kept, sizeof(sNow->kept), 1, sCapture) != 1 ||
        fwrite(sCaptureWords, sizeof(sCaptureWords[0]), sCaptureCount, sCapture) != sCaptureCount || fflush(sCapture) != 0) {
        Platform_Stop("The program cannot write the capture of the renderer.");
    }
}

void Renderer_SetCapture(const char *path)
{
    sCapture = fopen(path, "wb");
    if (sCapture == NULL) {
        Platform_Stop("The program cannot write the file %s.", path);
    }
}

int Renderer_Draw(const FrameRecord *before, const FrameRecord *now, double part, DisplayPicture *picture)
{
    static u8 packets[PACKET_BYTES] __attribute__((aligned(8)));
    DRAWENV drawing = now->drawing;
    const int isFine = now->scale != 1, slot = drawing.clip.y != 0;
    MATRIX view;
    unsigned int link;
    int buffer, from, isGood = 1;

    sBefore = before;
    sNow = now;
    sPart = part;
    if (!before->isGood || !MeanView(&before->gs.view, &now->gs.view, &view) || (part == 1 && !now->isScene)) {
        if (!now->isScene && part != 1) {
            return 0;
        }
        view = now->gs.view;
    }
    LibGpu_EndLink(); /* it keeps its link */
    link = Ps1_NextLink();
    LoadLibrary();
    LoadList();
    MoveParts();
    gGteIsFine = isFine;
    Gte_ForgetParts();
    GsOUT_PACKET_P = packets;
    DrawArenaBetween(&view);
    DrawModelsBetween(&view);
    if (GsOUT_PACKET_P > packets + sizeof(packets)) {
        Platform_Stop("The smooth picture has more packets than its memory can hold.");
    }
    PutPartsInPlace();

    LoadGpu();
    /* The list needs the settings that GsSwapDispBuff sent, for example with no dither. */
    LibGpu_PutDrawEnv(&drawing);
    if (isFine) {
        Gpu_SetFineScale(now->scale);
        if (sWholeScale != now->scale || sWholeDrawer != Gpu_FineDrawer()) {
            sWholeNumber[0] = sWholeNumber[1] = 0;
            sWholeScale = now->scale;
            sWholeDrawer = Gpu_FineDrawer();
        }
        /* In an evade, the game draws on its picture before the last one, which has the same place in the VRAM. If the
           renderer did not draw that picture, take the one of the game. Then the old picture has large pixels. */
        from = now->isCleared ? GPU_FINE_BLACK : sWholeNumber[slot] + 2 == now->number ? slot : GPU_FINE_VRAM;
        buffer = part == 1 ? slot : BETWEEN_BUFFER;
        Gpu_StartFine(drawing.clip.y, buffer, from, now->pictureColumns);
        if (part == 1) {
            sWholeNumber[slot] = now->number;
        }
        StartCapture(from);
    }
    LibGpu_DrawOTag(sNodes[0]);
    if (isFine) {
        EndCapture();
    }
    MixBarEnds();
    Gpu_EndFine();
    Gpu_Control(0x05000000u | ((unsigned int)now->shownY & 0x3FF) << 10 | ((unsigned int)now->shownX & 0x3FF));
    if (isFine) {
        isGood = Display_ReadFine(picture, now->pictureColumns);
    } else {
        Display_ReadWide(picture, now->pictureColumns);
    }
    Ps1_ForgetLinks(link);
    return isGood;
}
