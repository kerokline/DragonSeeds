/*
 * The part of the dragon gallery that uses the objects of the game (gallery.h). The build compiles
 * it one time for each disc, with the names of the main program.
 */
#include "common.h"
#include "exe.h"
#include "gallery.h"

void Gfx_InitView(void);
void Model_LoadDragon(s32 arg0, s32 arg1, s32 arg2);
void Model_LoadGearFiles(void);
void Model_UnpackGear(s32 idx, s32 a, s32 b);
void Model_InitCoords(void);
void Model_LinkObjects(s32 pl, s32 hide0, s32 hide2);
void Model_SetAnim(s32 i, s32 j);
void Model_Draw(s32 i, s32 hold);
void GsSetOrign(s32 a, s32 b);
void GsSetProjection(s32 h);
void SetDispMask(s32 a);

/* The town map. */
#define MAP_TURN 0x850
#define MAP_DISTANCE 0x2800

/* The tallest dragons need more room at the top. This is in lines of the large picture. */
#define DOWN 90
/* The ground is GROUND lines below the center at MAP_DISTANCE (measured in the pictures of --gallery). */
#define GROUND 53
#define GROUND_LINE 206

static s32 sCenterLine;

static void TakeOver(void (*frame)(void))
{
    s32 i;

    for (i = 0; i < 8; i++) {
        gModeFuncs[i] = frame;
    }
}

static void Load(int species, int form)
{
    static s32 hasGear;

    Gfx_InitView();
    /* The link needs the gear, but it is hidden, as on the town map with no gear. It stays in memory. */
    if (!hasGear) {
        Model_LoadGearFiles();
        Model_UnpackGear(0, 0, 0);
        hasGear = 1;
    }
    Model_LoadDragon(0, species, form);
    Model_InitCoords();
    Model_LinkObjects(0, 1, 1);
    Model_SetAnim(0, 0);
    gModelRots[0].vx = -0x20;
    gModelRots[0].vy = MAP_TURN;
    gModelRots[0].vz = 0x800;
    gModelCoords[0].coord.t[0] = 0;
    gModelCoords[0].coord.t[1] = 0x240;
    gModelCoords[0].coord.t[2] = MAP_DISTANCE;
}

static int SetMotion(int animation)
{
    Model_SetAnim(0, animation);
    return gModelAnims[0].unk8;
}

static void Place(int turn, int distance)
{
    gModelRots[0].vy = turn;
    gModelCoords[0].coord.t[2] = distance;
    sCenterLine = GROUND_LINE - GROUND * MAP_DISTANCE / distance;
}

static void DrawAt(int picture, const unsigned char back[3])
{
    SetDispMask(1);
    gClearColor[0] = back[0];
    gClearColor[1] = back[1];
    gClearColor[2] = back[2];
    gModelAnims[0].unk4 = picture;
    Model_Draw(0, 1);
}

static void Draw(int picture, const unsigned char back[3])
{
    GsSetOrign(gDrawWidths[0] / 2, sCenterLine);
    DrawAt(picture, back);
}

static void DrawPart(int picture, int column, int line, const unsigned char back[3])
{
    GsSetProjection(gProjectionDistance * GALLERY_SCALE);
    GsSetOrign(gDrawWidths[0] * GALLERY_SCALE / 2 - gDrawWidths[0] * column,
               gDrawHeights[0] * GALLERY_SCALE / 2 + DOWN - gDrawHeights[0] * line);
    DrawAt(picture, back);
}

static void ReadButtons(GalleryButtons *buttons)
{
    buttons->held = gPadHeld;
    buttons->pressed = gPadPressed;
    buttons->repeat = gPadRepeat;
}

#define FUNCTIONS { TakeOver, Load, SetMotion, Place, Draw, DrawPart, ReadButtons }
#ifdef VERSION_JP
const GalleryGame jp_gGallery = FUNCTIONS;
#else
const GalleryGame us_gGallery = FUNCTIONS;
#endif
