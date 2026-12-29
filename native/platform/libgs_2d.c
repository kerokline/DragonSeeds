/*
 * LIBGS: the sprites, the lines, the boxes and the polygons on the screen.
 *
 * The behavior was read from the library code of the US exe, the objects 2D_LIN0,
 * 2D_COM1, 2D_BOX0, 2D_PRIM, 2D_SP0 and 2D_SP1. The JP code is the same.
 *
 * Each function makes one packet in the work memory of GsSetWorkBase, and puts it in an
 * ordering table. The bits of an attribute are in the PsyQ manual: 31 hides the object,
 * 30 makes it transparent, 28 and 29 tell how it mixes, 27 is a sprite with no scale and
 * no rotation, 24 and 25 are the type of the texture, 22 and 23 reverse the sprite, and
 * 6 draws the texture with no color.
 */
#include <string.h>

#include "gs_state.h"
#include "gte_model.h"
#include "libgpu.h"
#include "libgte.h"
#include "platform.h"
#include "ps1_addr.h"

/* A line of one color. */
typedef struct {
    u32 attribute;
    s16 x0, y0, x1, y1;
    u8 r, g, b;
} GsLINE;

void Psx_GsSortLine(GsLINE *line, GsOT *table, int priority);
void Psx_GsSortBoxFill(GsBOXF *box, GsOT *table, int priority);
void Psx_GsSortPoly(void *polygon, GsOT *table, int priority);
void Psx_GsSortSprite(GsSPRITE *sprite, GsOT *table, int priority);
void Psx_GsSortFastSprite(GsSPRITE *sprite, GsOT *table, int priority);

#define SCALE_ONE 0x1000

static int sMove; /* the columns of Gs_MoveDrawing */

void Gs_MoveDrawing(int columns)
{
    sMove = columns;
    /* The GTE gives the points of the models and of the turned sprites. */
    Gte_SetOffset(gGs.position[0] + columns, gGs.position[1]);
}

/* The place of the column 0 of the game in the drawing area. */
static int Left(void)
{
    return gGs.position[0] + sMove;
}

static void (*sSortListener)(const GsSortedPart *part);

void Gs_SetSortListener(void (*listener)(const GsSortedPart *part))
{
    sSortListener = listener;
}

static void (*sPacketListener)(void);

void Gs_SetPacketListener(void (*listener)(void))
{
    sPacketListener = listener;
}

/* The caller of the function that has this macro. */
#define TELL(kind, object, x, y, w, h, texture, color)                                                            \
    do {                                                                                                          \
        if (sPacketListener != NULL) {                                                                            \
            sPacketListener();                                                                                    \
        }                                                                                                         \
        if (sSortListener != NULL) {                                                                              \
            GsSortedPart part = { kind, object, __builtin_return_address(0), (x) + Left(),                        \
                                  (y) + gGs.position[1], w, h, texture, (color) & 0xFFFFFF };                     \
            sSortListener(&part);                                                                                 \
        }                                                                                                         \
    } while (0)

/* The words of the next packet. The word 0 is its tag. */
static unsigned int *NextPacket(void)
{
    return (unsigned int *)(void *)GsOUT_PACKET_P;
}

/* Put the next packet, with COUNT words after its tag, in the table. */
static void EndPacket(GsOT *table, int priority, int count)
{
    unsigned int *packet = NextPacket();
    int entry = (int)((priority & 0xFFFF) - table->offset);
    unsigned int *place;

    if (entry < 0 || entry >= 1 << table->length) {
        /* The library prints an error or nothing, and writes outside the table. */
        Platform_Stop("The game drew with the priority %d. The table has the priorities %u to %u.",
                      priority & 0xFFFF, table->offset, table->offset + (1u << table->length) - 1);
    }
    place = (unsigned int *)(void *)&table->org[entry];
    packet[0] = (unsigned int)count << 24 | PACKET_LINK(*place);
    *place = PACKET_LINK(PS1_LINK(packet));
    GsOUT_PACKET_P = (u8 *)&packet[count + 1];
}

static int IsHidden(u32 attribute)
{
    return attribute >> 31;
}

/* The setting of the GPU before a packet: the way to mix, and the dither. */
static unsigned int ModeWord(u32 attribute)
{
    return 0xE1000200u | (attribute >> 23 & 0x60);
}

/* The type of the texture, and its page. */
static unsigned int SpriteModeWord(const GsSPRITE *sprite)
{
    return ModeWord(sprite->attribute) | (sprite->attribute >> 17 & 0x180) | (sprite->tpage & 0x1F);
}

static unsigned int ColorWord(unsigned int code, u32 attribute, int r, int g, int b)
{
    return code << 24 | (attribute >> 5 & 0x2000000) | (unsigned int)b << 16 | (unsigned int)g << 8 | (unsigned int)r;
}

static unsigned int SpriteColorWord(unsigned int code, const GsSPRITE *sprite)
{
    return ColorWord(code, sprite->attribute, sprite->r, sprite->g, sprite->b) |
           (sprite->attribute << 18 & 0x1000000);
}

static unsigned int PlaceWord(int x, int y)
{
    return ((unsigned int)y & 0xFFFF) << 16 | ((unsigned int)x & 0xFFFF);
}

static unsigned int TextureWord(int u, int v, unsigned int high)
{
    return ((unsigned int)u & 0xFF) | ((unsigned int)v & 0xFF) << 8 | high;
}

static unsigned int ClutBits(const GsSPRITE *sprite)
{
    return (unsigned int)sprite->cy << 22 | ((unsigned int)sprite->cx << 12 & 0x3F0000);
}

/* ---- The objects with one color ---- */

void Psx_GsSortLine(GsLINE *line, GsOT *table, int priority)
{
    unsigned int *packet = NextPacket();

    if (IsHidden(line->attribute)) {
        return;
    }
    TELL('L', line, line->x0, line->y0, line->x1 - line->x0, line->y1 - line->y0, 0,
         ColorWord(0, 0, line->r, line->g, line->b));
    packet[1] = ModeWord(line->attribute);
    packet[2] = ColorWord(0x40, line->attribute, line->r, line->g, line->b);
    packet[3] = PlaceWord(line->x0 + Left(), line->y0 + gGs.position[1]);
    packet[4] = PlaceWord(line->x1 + Left(), line->y1 + gGs.position[1]);
    EndPacket(table, priority, 4);
}

void Psx_GsSortBoxFill(GsBOXF *box, GsOT *table, int priority)
{
    unsigned int *packet = NextPacket();

    if (IsHidden(box->attribute)) {
        return;
    }
    TELL('B', box, box->x, box->y, box->w, box->h, 0, ColorWord(0, 0, box->r, box->g, box->b));
    /* The library also has the type of a texture here. It has no effect on a box. */
    packet[1] = ModeWord(box->attribute) | (box->attribute >> 17 & 0x180);
    packet[2] = ColorWord(0x60, box->attribute, box->r, box->g, box->b);
    packet[3] = PlaceWord(box->x + Left(), box->y + gGs.position[1]);
    packet[4] = PlaceWord(box->w, box->h);
    EndPacket(table, priority, 4);
}

/* POLYGON is a packet of LIBGPU. The function copies it, and adds the center of the
   picture to each point. */
void Psx_GsSortPoly(void *polygon, GsOT *table, int priority)
{
    const unsigned int *from = polygon;
    unsigned int *packet = NextPacket();
    unsigned int code = from[1] >> 24;
    int textured = (code & 4) != 0, shaded = (code & 0x10) != 0;
    int corners = code & 8 ? 4 : 3;
    int step = 1 + textured + shaded; /* the words from one corner to the next one */
    int last = 2 + (corners - 1) * step;
    int at = 1;
    int i;

    TELL('G', polygon, (s16)from[2], (s16)(from[2] >> 16), (s16)from[last] - (s16)from[2],
         (s16)(from[last] >> 16) - (s16)(from[2] >> 16), textured ? from[3] : 0, from[1]);
    for (i = 0; i < corners; i++) {
        if (i == 0 || shaded) {
            packet[at] = from[at];
            at++;
        }
        packet[at] = PlaceWord((int)(from[at] & 0xFFFF) + Left(), (int)(from[at] >> 16) + gGs.position[1]);
#ifdef GPU_HAS_FINE_PICTURE
        /* The floor of the arena is the only part here that comes from the GTE, and that has these packets. */
        if (gGteIsFine && textured && shaded) {
            packet[at] = Gte_FindParts(from[at], packet[at]);
        }
#endif
        at++;
        if (textured) {
            packet[at] = from[at];
            at++;
        }
    }
    EndPacket(table, priority, at - 1);
}

/* ---- The sprites ---- */

static unsigned int SpriteTexture(const GsSPRITE *sprite)
{
    return TextureWord(sprite->u, sprite->v, (unsigned int)sprite->tpage << 16);
}

/* A sprite of the GPU: its left top corner is at X, Y. */
static void SortRectangle(const GsSPRITE *sprite, int x, int y, GsOT *table, int priority)
{
    unsigned int *packet = NextPacket();

    packet[1] = SpriteModeWord(sprite);
    packet[2] = SpriteColorWord(0x64, sprite);
    packet[3] = PlaceWord(x + Left(), y + gGs.position[1]);
    packet[4] = TextureWord(sprite->u, sprite->v, ClutBits(sprite));
    packet[5] = PlaceWord(sprite->w, sprite->h);
    EndPacket(table, priority, 5);
}

/* The offset of the GTE has the columns of Gs_MoveDrawing. */
static unsigned int ProjectCorner(const SVECTOR *corner)
{
    unsigned int place = Gte_Project(corner);

    return PlaceWord((int)(place & 0xFFFF), (int)(place >> 16));
}

/* A sprite with a scale, a rotation or a reversed side is a polygon with four corners.
   The library turns it with the GTE, at the distance of the screen. */
static void SortTurned(const GsSPRITE *sprite, GsOT *table, int priority)
{
    unsigned int *packet = NextPacket();
    u32 attribute = sprite->attribute;
    MATRIX matrix = gGs.identity;
    SVECTOR corner[4];
    VECTOR vector;
    unsigned int page;
    int left = sprite->u, right = sprite->u + sprite->w - 1;
    int top = sprite->v, bottom = sprite->v + sprite->h - 1;
    int i;

    if (sprite->rotate != 0) {
        SVECTOR rotation = { 0, 0, (s16)(sprite->rotate / 360), 0 };

        Psx_RotMatrix(&rotation, &matrix);
    }
    if (sprite->scalex != SCALE_ONE || sprite->scaley != SCALE_ONE) {
        vector.vx = sprite->scalex;
        vector.vy = sprite->scaley;
        vector.vz = 0;
        Psx_ScaleMatrix(&matrix, &vector);
    }
    vector.vx = sprite->x;
    vector.vy = sprite->y;
    vector.vz = gGteControl[GTE_PROJECTION];
    Psx_TransMatrix(&matrix, &vector);
    Psx_SetRotMatrix(&matrix);
    Psx_SetTransMatrix(&matrix);
    for (i = 0; i < 4; i++) {
        corner[i].vx = (s16)(-sprite->mx + (i & 1 ? sprite->w : 0));
        corner[i].vy = (s16)(-sprite->my + (i & 2 ? sprite->h : 0));
        corner[i].vz = 0;
    }
    if (attribute & 0x800000) {
        right = sprite->u;
        left = sprite->u + sprite->w - 1;
    }
    if (attribute & 0x400000) {
        bottom = sprite->v;
        top = sprite->v + sprite->h - 1;
    }
    page = (sprite->tpage & 0x1Fu) << 16 | (attribute >> 1 & 0x1800000) | (attribute >> 7 & 0x600000);
    packet[1] = SpriteColorWord(0x2C, sprite);
    packet[2] = ProjectCorner(&corner[0]);
    packet[3] = TextureWord(left, top, ClutBits(sprite));
    packet[4] = ProjectCorner(&corner[1]);
    packet[5] = TextureWord(right, top, page);
    packet[6] = ProjectCorner(&corner[2]);
    packet[7] = TextureWord(left, bottom, 0);
    packet[8] = ProjectCorner(&corner[3]);
    packet[9] = TextureWord(right, bottom, 0);
    EndPacket(table, priority, 9);
}

void Psx_GsSortSprite(GsSPRITE *sprite, GsOT *table, int priority)
{
    int plain = sprite->scalex == SCALE_ONE && sprite->scaley == SCALE_ONE && sprite->rotate == 0 &&
                (sprite->attribute & 0xC00000) == 0;

    if (IsHidden(sprite->attribute) || sprite->w == 0 || sprite->h == 0) {
        return;
    }
    TELL('S', sprite, sprite->x - sprite->mx * sprite->scalex / SCALE_ONE, sprite->y - sprite->my * sprite->scaley / SCALE_ONE,
         sprite->w * sprite->scalex / SCALE_ONE, sprite->h * sprite->scaley / SCALE_ONE, SpriteTexture(sprite),
         ColorWord(0, 0, sprite->r, sprite->g, sprite->b));
    if (plain || (sprite->attribute >> 27 & 1)) {
        SortRectangle(sprite, sprite->x - sprite->mx, sprite->y - sprite->my, table, priority);
    } else {
        SortTurned(sprite, table, priority);
    }
}

/* A sprite with no scale, no rotation and no center. */
void Psx_GsSortFastSprite(GsSPRITE *sprite, GsOT *table, int priority)
{
    if (IsHidden(sprite->attribute) || sprite->w == 0 || sprite->h == 0) {
        return;
    }
    TELL('F', sprite, sprite->x, sprite->y, sprite->w, sprite->h, SpriteTexture(sprite),
         ColorWord(0, 0, sprite->r, sprite->g, sprite->b));
    SortRectangle(sprite, sprite->x, sprite->y, table, priority);
}
