/*
 * LIBGS: the coordinate systems and the models.
 *
 * The behavior was read from the library code of the US exe. The JP code of these objects
 * is the same. tools/native/model_record.lua records the results of the library with
 * invented models, and model_test.c compares them.
 *
 * A model is a TMD: one table of objects, and for each object its points, its normals and
 * its primitives. A TMD holds PS1 addresses in words of 32 bits, so it must be in the
 * memory of ps1_addr.h. The game loads all its models there.
 */
#include <string.h>

#include "gs_state.h"
#include "gte_model.h"
#include "libgpu.h"
#include "libgte.h"
#include "platform.h"
#include "ps1_addr.h"

void Psx_GsInitCoordinate2(GsCOORDINATE2 *super, GsCOORDINATE2 *c);
void Psx_GsSetLsMatrix(MATRIX *matrix);
void Psx_GsSetLightMatrix(MATRIX *matrix);
void Psx_GsMapModelingData(u32 *model);
void Psx_GsGetLw(GsCOORDINATE2 *c, MATRIX *world);
void Psx_GsGetLs(GsCOORDINATE2 *c, MATRIX *screen);
void Psx_GsGetLws(GsCOORDINATE2 *c, MATRIX *world, MATRIX *screen);
void Psx_GsLinkObject4(u32 *model, GsDOBJ2 *object, int number);
void Psx_GsSortObject4(GsDOBJ2 *object, GsOT *table, int shift, u32 *work);

/* ---- The coordinate systems ---- */

/* The library has room for this number of systems from an object to the world. */
#define PATH_MAX_SYSTEMS 32

void Psx_GsInitCoordinate2(GsCOORDINATE2 *super, GsCOORDINATE2 *c)
{
    c->coord = gGs.identity;
    c->super = super;
    c->flg = 0;
    if (super != NULL) {
        super->sub = c;
    }
}

void Gs_Combine(const MATRIX *a, const MATRIX *b, MATRIX *out)
{
    MATRIX result = *a;
    s32 place[3];
    int i;

    Gte_ApplyMatrixLV(a, b->t[0], b->t[1], b->t[2], place);
    Gte_MulMatrix(&result, b);
    memcpy(out->m, result.m, sizeof(out->m));
    for (i = 0; i < 3; i++) {
        out->t[i] = (s32)((u32)place[i] + (u32)result.t[i]);
    }
}

/*
 * The matrix from the system C to the world. WORKM keeps the matrix of each system for the
 * rest of the frame. FLG tells if it is good: it is 0 after a change of COORD, or the
 * number of the frame.
 */
void Psx_GsGetLw(GsCOORDINATE2 *c, MATRIX *world)
{
    GsCOORDINATE2 *path[PATH_MAX_SYSTEMS];
    int count = 0;
    int changed = -1; /* the last system on the path that changed */

    for (;;) {
        if (count == PATH_MAX_SYSTEMS) {
            Platform_Stop("An object of the game has more than %d systems above it.", PATH_MAX_SYSTEMS);
        }
        path[count] = c;
        if (c->super == NULL) {
            if (c->flg == gGs.frameCount || c->flg == 0) {
                c->workm = c->coord;
                *world = c->workm;
                c->flg = gGs.frameCount;
            } else {
                /* The world did not change, so start at the last system that did. */
                count = changed + 1;
                *world = path[count]->workm;
            }
            break;
        }
        if (c->flg == gGs.frameCount) {
            *world = c->workm;
            break;
        }
        if (c->flg == 0) {
            changed = count;
        }
        c = c->super;
        count++;
    }
    while (count > 0) {
        count--;
        Gs_Combine(world, &path[count]->coord, world);
        path[count]->workm = *world;
        path[count]->flg = gGs.frameCount;
    }
}

/* The matrix from the system C to the camera. */
void Psx_GsGetLs(GsCOORDINATE2 *c, MATRIX *screen)
{
    Psx_GsGetLw(c, screen);
    Gs_Combine(&gGs.view, screen, screen);
}

void Psx_GsGetLws(GsCOORDINATE2 *c, MATRIX *world, MATRIX *screen)
{
    Psx_GsGetLw(c, world);
    *screen = *world;
    Gs_Combine(&gGs.view, screen, screen);
}

void Gs_FollowSystem(GsCOORDINATE2 *super)
{
    MATRIX world, back;
    s32 place[3];
    int row, column;

    Psx_GsGetLw(super, &world);
    memset(&back, 0, sizeof(back));
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 3; column++) {
            back.m[row][column] = world.m[column][row];
        }
    }
    Gte_ApplyMatrixLV(&back, world.t[0], world.t[1], world.t[2], place);
    for (row = 0; row < 3; row++) {
        back.t[row] = (s32)(0u - (u32)place[row]);
    }
    Gs_Combine(&gGs.view, &back, &gGs.view);
}

void Psx_GsSetLsMatrix(MATRIX *matrix)
{
    Psx_SetRotMatrix(matrix);
    Psx_SetTransMatrix(matrix);
}

/* Turn the lights to the system of an object. The matrix of the points does not change. */
void Psx_GsSetLightMatrix(MATRIX *matrix)
{
    MATRIX light = gGs.lightDirection;
    int rotation[GTE_TRANSLATION - GTE_ROTATION];

    memcpy(rotation, &gGteControl[GTE_ROTATION], sizeof(rotation));
    Gte_MulMatrix(&light, matrix);
    memcpy(&gGteControl[GTE_ROTATION], rotation, sizeof(rotation));
    Gte_SetMatrix(GTE_LIGHT, &light);
}

/* ---- The TMD ---- */

/* The words of one object in a TMD. Each place is a PS1 address after GsMapModelingData. */
enum {
    TMD_POINTS = 0,
    TMD_NORMALS = 2,
    TMD_PRIMITIVES = 4,
    TMD_PRIMITIVE_COUNT = 5,
    TMD_OBJECT_WORDS = 7
};

/* MODEL is the word after the first one of the file: the flags, the number of objects,
   and the objects. Bit 0 of the flags tells that the places are addresses. */
void Psx_GsMapModelingData(u32 *model)
{
    u32 *objects = &model[2];
    u32 base = Ps1_AddressOf(objects);
    u32 i;

    if (model[0] & 1) {
        return;
    }
    if (base == 0) {
        Platform_Stop("The game used a model that is not in the memory of the PS1.");
    }
    model[0] |= 1;
    for (i = 0; i < model[1]; i++) {
        u32 *object = &objects[i * TMD_OBJECT_WORDS];

        object[TMD_POINTS] += base;
        object[TMD_NORMALS] += base;
        object[TMD_PRIMITIVES] += base;
    }
}

/* The place that a word of an object names. */
static void *ModelPlace(u32 address)
{
    void *place = Ps1_FindAddress(address);

    if (place == NULL) {
        Platform_Stop("A model of the game has the address 0x%08X. The native build has no memory there.", address);
    }
    return place;
}

/* The bits of the code of a primitive. The code of a packet has the same bits. */
#define CODE_POLYGON 0x20
#define CODE_SMOOTH 0x10  /* a color for each corner */
#define CODE_QUAD 0x08
#define CODE_TEXTURE 0x04
#define CODE_CLEAR 0x02   /* the color of the picture shows through */
#define CODE_NO_LIGHT 0x01
#define FLAG_GRADATION 0x04 /* in the flags: a light primitive has a color for each corner */

/* The parts of one primitive, as places in bytes from its start. */
typedef struct {
    unsigned int code;
    int corners;
    int gradation;
    int colors, colorCount;
    int points, pointStep;
    int normals, normalStep; /* the step is 0 if all corners have one normal */
    int size;
} Layout;

/*
 * The first word of a primitive is the length of its packet, its length here, the flags and
 * the code. After it come the texture words, the colors, and the numbers of the normals and
 * of the points.
 */
static Layout ReadLayout(const u8 *primitive)
{
    Layout layout;
    unsigned int code = primitive[3];
    int smooth = (code & CODE_SMOOTH) != 0;
    int numbers;

    if ((code & 0xE0) != CODE_POLYGON || ((code & CODE_NO_LIGHT) && (primitive[2] & FLAG_GRADATION))) {
        Platform_Stop("A model has a primitive with the code 0x%02X and the flags 0x%02X. "
                      "The library does not have it.", code, primitive[2]);
    }
    layout.code = code;
    layout.corners = code & CODE_QUAD ? 4 : 3;
    layout.gradation = !(code & CODE_TEXTURE) && (primitive[2] & FLAG_GRADATION) != 0;
    layout.colors = 4 + (code & CODE_TEXTURE ? layout.corners * 4 : 0);
    if (code & CODE_NO_LIGHT) {
        layout.colorCount = smooth ? layout.corners : 1;
    } else {
        layout.colorCount = code & CODE_TEXTURE ? 0 : layout.gradation ? layout.corners : 1;
    }
    numbers = layout.colors + layout.colorCount * 4;
    layout.normals = numbers;
    if (code & CODE_NO_LIGHT) {
        layout.points = numbers;
        layout.pointStep = 2;
        layout.normalStep = 0;
    } else if (smooth) {
        layout.points = numbers + 2;
        layout.pointStep = 4;
        layout.normalStep = 4;
    } else {
        layout.points = numbers + 2;
        layout.pointStep = 2;
        layout.normalStep = 0;
    }
    layout.size = (layout.points + (layout.corners - 1) * layout.pointStep + 2 + 3) / 4 * 4;
    return layout;
}

/*
 * Give the object NUMBER of a TMD to OBJECT. The function writes the number of primitives
 * of the same type in the first two bytes of the first one, for GsSortObject4.
 */
void Psx_GsLinkObject4(u32 *model, GsDOBJ2 *object, int number)
{
    u32 *words = &model[number * TMD_OBJECT_WORDS];
    u8 *primitive = ModelPlace(words[TMD_PRIMITIVES]);
    u8 *first = primitive;
    u32 left = words[TMD_PRIMITIVE_COUNT];
    u16 run = 0;

    object->tmd = words;
    for (; left > 0; left--) {
        Layout layout = ReadLayout(primitive);

        if (primitive[3] != first[3] || primitive[2] != first[2]) {
            memcpy(first, &run, sizeof(run));
            first = primitive;
            run = 0;
        }
        run++;
        primitive += layout.size;
    }
    memcpy(first, &run, sizeof(run));
}

/* ---- The drawing ---- */

enum { MODE_LIGHT, MODE_FOG, MODE_NO_LIGHT };

typedef struct {
    const SVECTOR *points, *normals;
    GsOT *table;
    int shift;
    int mode;
    int clear; /* the object is transparent */
} Drawing;

static u32 ReadWord(const u8 *place)
{
    u32 word;

    memcpy(&word, place, sizeof(word));
    return word;
}

static const SVECTOR *Corner(const SVECTOR *list, const u8 *primitive, int first, int step, int corner)
{
    u16 number;

    memcpy(&number, primitive + first + corner * step, sizeof(number));
    return &list[number];
}

/* The place I of the last three. In a fine picture of the renderer, it has the part of a pixel too. */
static u32 ScreenPlace(int i)
{
#ifdef GPU_HAS_FINE_PICTURE
    if (gGteIsFine) {
        return gGteFinePlaces[i];
    }
#endif
    return gGteData[GTE_SXY0 + i];
}

/* Find the corners on the screen, and the depth in OTZ. The result is 0 if the GTE has an
   error or the camera sees the back. */
static int ProjectPrimitive(const Drawing *drawing, const Layout *layout, const u8 *primitive, u32 places[4])
{
    int i;

    for (i = 0; i < 3; i++) {
        Gte_LoadPoint(i, Corner(drawing->points, primitive, layout->points, layout->pointStep, i));
    }
    Gte_Command(GTE_RTPT);
    if (Gte_Flag() & GTE_FLAG_ERROR) {
        return 0;
    }
    Gte_Command(GTE_NCLIP);
    if ((int)gGteData[GTE_MAC0] <= 0) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        places[i] = ScreenPlace(i);
    }
    if (layout->corners == 3) {
        Gte_Command(GTE_AVSZ3);
        return 1;
    }
    Gte_LoadPoint(0, Corner(drawing->points, primitive, layout->points, layout->pointStep, 3));
    Gte_Command(GTE_RTPS);
    if (Gte_Flag() & GTE_FLAG_ERROR) {
        return 0;
    }
    places[3] = ScreenPlace(2);
    Gte_Command(GTE_AVSZ4);
    return 1;
}

/*
 * The color of each corner before the light. The high 8 bits of the first one are the code
 * of the packet. The library does not clear the high 8 bits of the others.
 */
static void ReadColors(const Drawing *drawing, const Layout *layout, const u8 *primitive, u32 colors[4])
{
    u32 clear = drawing->clear ? (u32)CODE_CLEAR << 24 : 0;
    int i;

    for (i = 0; i < layout->corners; i++) {
        if (layout->colorCount == 0) {
            /* The texture has the colors. */
            colors[i] = 0x808080 | layout->code << 24 | clear;
        } else {
            colors[i] = ReadWord(primitive + layout->colors + (layout->colorCount > 1 ? i * 4 : 0));
            if (!layout->gradation && !(layout->code & CODE_TEXTURE) && (i == 0 || !(layout->code & CODE_NO_LIGHT))) {
                colors[i] |= clear;
            }
        }
    }
    if (layout->gradation) {
        if (!(layout->code & CODE_SMOOTH)) {
            colors[0] = (colors[0] & 0xFFFFFF) | (layout->code | CODE_SMOOTH) << 24;
        }
    } else if ((layout->code & CODE_TEXTURE) && (layout->code & CODE_NO_LIGHT)) {
        colors[0] = (colors[0] & 0xFFFFFF) | (layout->code & ~(u32)CODE_NO_LIGHT) << 24 | clear;
    }
}

/*
 * Put the light on the color of each corner.
 *
 * In a smooth quad the library finds the color 3 first. Then it loads the normal 0 in V0,
 * and starts the next command at once. That command reads x and y of V0 before the load
 * arrives, and z after it. So the color 0 comes from x and y of the normal 3, and from z of
 * the normal 0. This is an error of the library, and the PS1 shows that color. The record
 * from the emulator has it in each quad. The functions with a gradation wait for the load.
 */
static void LightCorners(const Drawing *drawing, const Layout *layout, const u8 *primitive, u32 colors[4], int count)
{
    int late = count == 4 && !layout->gradation;
    int i;

    for (i = 0; i < count; i++) {
        SVECTOR normal = *Corner(drawing->normals, primitive, layout->normals, layout->normalStep, i);

        if (late && i == 0) {
            const SVECTOR *old = Corner(drawing->normals, primitive, layout->normals, layout->normalStep, 3);

            normal.vx = old->vx;
            normal.vy = old->vy;
        }
        Gte_SetData(GTE_RGBC, colors[i]);
        Gte_LoadPoint(0, &normal);
        Gte_Command(drawing->mode == MODE_FOG ? GTE_NCDS : GTE_NCCS);
        colors[i] = gGteData[GTE_RGB2];
    }
}

/* Put the packet in the table. The depth gives the entry. */
static void LinkPacket(const Drawing *drawing, const Layout *layout, unsigned int *packet, int count)
{
    const GsOT *table = drawing->table;
    u32 entry = layout->gradation ? gGteData[GTE_OTZ] >> drawing->shift
                                  : (gGteData[GTE_OTZ] - table->offset) >> drawing->shift & 0xFFFF;
    unsigned int *place;

    if (entry >= 1u << table->length) {
        /* The library writes outside the table. */
        Platform_Stop("A model has a primitive at the depth %u. The ordering table has no entry for it.",
                      gGteData[GTE_OTZ]);
    }
    place = (unsigned int *)(void *)&table->org[entry];
    packet[0] = (unsigned int)count << 24 | PACKET_LINK(*place);
    if (layout->gradation) {
        *place = 0;
    }
    PACKET_SET_LINK(*place, PS1_LINK(packet));
}

static const MATRIX *sDepthMatrix, *sScreenMatrix;

void Gs_SetDepthMatrix(const MATRIX *depth, const MATRIX *screen)
{
    sDepthMatrix = depth;
    sScreenMatrix = screen;
}

/* Put the depth of the primitive with the depth matrix in OTZ. If the GTE has an error there, OTZ stays. */
static void FindOtherDepth(const Drawing *drawing, const Layout *layout, const u8 *primitive)
{
    MATRIX matrix = *sDepthMatrix;
    u32 depth = gGteData[GTE_OTZ];
    int isGood, i;

    Psx_GsSetLsMatrix(&matrix);
    for (i = 0; i < 3; i++) {
        Gte_LoadPoint(i, Corner(drawing->points, primitive, layout->points, layout->pointStep, i));
    }
    Gte_Command(GTE_RTPT);
    isGood = !(Gte_Flag() & GTE_FLAG_ERROR);
    if (layout->corners == 4) {
        Gte_LoadPoint(0, Corner(drawing->points, primitive, layout->points, layout->pointStep, 3));
        Gte_Command(GTE_RTPS);
        isGood &= !(Gte_Flag() & GTE_FLAG_ERROR);
    }
    Gte_Command(layout->corners == 3 ? GTE_AVSZ3 : GTE_AVSZ4);
    if (!isGood) {
        gGteData[GTE_OTZ] = depth;
    }
    matrix = *sScreenMatrix;
    Psx_GsSetLsMatrix(&matrix);
}

static void DrawPrimitive(const Drawing *drawing, const Layout *layout, const u8 *primitive)
{
    unsigned int *packet = (unsigned int *)(void *)GsOUT_PACKET_P;
    int lit = !(layout->code & CODE_NO_LIGHT) && drawing->mode != MODE_NO_LIGHT;
    int smooth = (layout->code & CODE_SMOOTH) != 0 || layout->gradation;
    u32 places[4], colors[4];
    int count = 1;
    int i;

    if (!ProjectPrimitive(drawing, layout, primitive, places)) {
        return;
    }
    ReadColors(drawing, layout, primitive, colors);
    if (layout->colorCount == 0 && !lit) {
        /* With no light, a texture needs only one color. */
        if (smooth) {
            colors[0] = (colors[0] & ~((u32)CODE_SMOOTH << 24)) | (u32)CODE_NO_LIGHT << 24;
            smooth = 0;
        }
    }
    if (lit) {
        LightCorners(drawing, layout, primitive, colors, smooth ? layout->corners : 1);
    }
    for (i = 0; i < layout->corners; i++) {
        if (i == 0 || smooth) {
            packet[count++] = colors[i];
        }
        packet[count++] = places[i];
        if (layout->code & CODE_TEXTURE) {
            packet[count++] = ReadWord(primitive + 4 + i * 4);
        }
    }
    if (sDepthMatrix != NULL) {
        FindOtherDepth(drawing, layout, primitive);
    }
    LinkPacket(drawing, layout, packet, count - 1);
    GsOUT_PACKET_P = (u8 *)&packet[count];
}

static void (*sObjectListener)(const GsDOBJ2 *object, GsOT *table, int shift);

void Gs_SetObjectListener(void (*listener)(const GsDOBJ2 *object, GsOT *table, int shift))
{
    sObjectListener = listener;
}

/*
 * The bits of an attribute: 31 hides the object, 30 makes it transparent, 9 to 11 divide
 * the primitives, 6 turns the light off, and 5 gives the object its own light mode, in the
 * bits 3 and 4. The library also puts numbers of its own in WORK, the scratchpad. The game
 * does not read them, and they are not here.
 */
void Psx_GsSortObject4(GsDOBJ2 *object, GsOT *table, int shift, u32 *work)
{
    u32 attribute = object->attribute;
    u32 left = object->tmd[TMD_PRIMITIVE_COUNT];
    const u8 *primitive;
    Drawing drawing;

    (void)work;
    if (sObjectListener != NULL) {
        sObjectListener(object, table, shift);
    }
    if (attribute >> 31) {
        return;
    }
    if (attribute >> 9 & 7) {
        Platform_Stop("The game drew a model with divided primitives. The native build does not have this yet.");
    }
    drawing.points = ModelPlace(object->tmd[TMD_POINTS]);
    drawing.normals = ModelPlace(object->tmd[TMD_NORMALS]);
    drawing.table = table;
    drawing.shift = shift;
    drawing.clear = attribute >> 30 & 1;
    if (attribute >> 6 & 1) {
        drawing.mode = MODE_NO_LIGHT;
    } else if ((attribute >> 5 & 1 ? attribute >> 3 : (u32)gGs.lightMode) & 1) {
        drawing.mode = MODE_FOG;
    } else {
        drawing.mode = MODE_LIGHT;
    }

    primitive = ModelPlace(object->tmd[TMD_PRIMITIVES]);
    while (left > 0) {
        Layout layout = ReadLayout(primitive);
        u16 run, i;

        memcpy(&run, primitive, sizeof(run));
        if (run == 0 || run > left) {
            Platform_Stop("The game drew a model that GsLinkObject4 did not prepare.");
        }
        for (i = 0; i < run; i++) {
            DrawPrimitive(&drawing, &layout, primitive);
            primitive += layout.size;
        }
        left -= run;
    }
}
