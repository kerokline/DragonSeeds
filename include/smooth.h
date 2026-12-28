#ifndef SMOOTH_H
#define SMOOTH_H
/*
 * The smooth battles and the smooth scenes of the native build (docs/frame-rate.md).
 *
 * The game makes 30 pictures in one second. The native build can draw one more picture
 * between two of them. The game C tells here which parts of a picture this can move:
 *
 *   SMOOTH_FRAME(gNormalSpeed != 0);         a picture of the battle starts. Not 0: the game clears it
 *   SMOOTH_SCENE();                          the same for a scene with no battle. Its parts can move by less than a pixel
 *   SMOOTH_ARENA(Battle_DrawArena);          call this function, which draws a part of the arena
 *   SMOOTH_FIGHTER(1); ... SMOOTH_FIGHTER(0);   the models between the two are a fighter
 *   SMOOTH_MODEL(1); ... SMOOTH_MODEL(0);       the models between the two are an effect
 *   SMOOTH_PLACE(effect, fighter, age);         the parts that come next are of this effect of this fighter
 *   SMOOTH_GROUP(x, y);                         the parts that come next, up to the next SMOOTH_PLACE, are one thing at
 *                                               X, Y: each one moves by the step of the thing
 *   SMOOTH_SLIDE(number, x, y); ... SMOOTH_SLIDE_END();   all that the library draws between the two is on the panel
 *                                               NUMBER, which is at X, Y. No part of it needs a mark
 *   SMOOTH_PART(packet, number, age);           PACKET is the part NUMBER of the effect
 *   SMOOTH_POLY(number, age);                   the same for the packet that the next GsSortPoly or GsSortBoxFill makes
 *   SMOOTH_SPRITE(sprite, number, age);         the same for the next GsSortSprite or GsSortFastSprite of SPRITE
 *   SMOOTH_BAR(sprite, number, age);            the same for a bar: its ends can be at a part of a column
 *   SMOOTH_BOX(number, age);                    as SMOOTH_POLY, for a box of one color that grows. The color does not move
 *   SMOOTH_PULSE(number, row);                  the next part of the library goes brighter and darker, for example the
 *                                               highlight of a row. NUMBER is one for each highlight of the game. The color
 *                                               is halfway, but not if the highlight goes to another ROW. No place is necessary
 *   SMOOTH_FINE(x, y);                          the last mark is of a part that is at X, Y more, in 1/4096 of a pixel
 *   SMOOTH_PAN(sprite, number, age);            as SMOOTH_SPRITE, for a sprite that shows another part of its picture
 *                                               in each step: the picture moves, and not the edge of the sprite
 *   SMOOTH_SCALED(sprite, number, age, x);      as SMOOTH_SPRITE, for a sprite with a scale and no turn. X is its exact
 *                                               place, in 1/4096 of a pixel
 *
 * The last three are for a SMOOTH_SCENE. The game cuts such a place to a full pixel.
 *
 * A part moves from its place in the picture before if that picture has the same effect, fighter and number,
 * and no age is smaller now. So an age is a count that starts again when the game uses a part again. Give 0
 * if the game does not do that. For the sparks of a strike it is the light with a minus sign: a spark only
 * goes darker, and it is brighter when the game uses it again (data of the US disc). The steps 12 and 13 of
 * the small aqua and storm shots are in the row of the next part, so they have another number. For the bar of
 * a hit it is the length with a minus sign: the bar only goes shorter. All other parts stay as the game drew them.
 *
 * A group is for a thing with parts that come and go, for example the eyes of a face that opens and closes them. A part
 * with no picture before it then moves with the others. If the thing itself is new, or its step is large, it stays.
 *
 * A panel (SMOOTH_SLIDE) is a group for a scene, also with text that changes. Only the step of X and Y counts, so they can
 * be the place of any part of the panel, or the distance that it still has to go. Each panel has its own number, and each
 * call with this number must give the same kind of place. A mark between the two has priority for its part.
 *
 * PS1 build (PSX): SMOOTH_ARENA is only the call, and the others are nothing. So the retail code stays.
 *
 * Host build: the platform layer defines the functions (native/platform/smooth_battle.c).
 */
#ifdef PSX
#define SMOOTH_FRAME(isCleared)
#define SMOOTH_ARENA(function) function()
#define SMOOTH_FIGHTER(isOn)
#define SMOOTH_MODEL(isOn)
#define SMOOTH_PLACE(effect, fighter, age)
#define SMOOTH_GROUP(x, y)
#define SMOOTH_PART(packet, number, age)
#define SMOOTH_POLY(number, age)
#define SMOOTH_SPRITE(sprite, number, age)
#define SMOOTH_BAR(sprite, number, age)
#define SMOOTH_SCENE()
#define SMOOTH_SLIDE(number, x, y)
#define SMOOTH_SLIDE_END()
#define SMOOTH_BOX(number, age)
#define SMOOTH_PULSE(number, row)
#define SMOOTH_FINE(x, y)
#define SMOOTH_PAN(sprite, number, age)
#define SMOOTH_SCALED(sprite, number, age, x)
#else
/* The objects of the game that move the arena. */
typedef struct {
    int *yaw, *lastYaw;     /* the direction of the camera, and the one that the strips had: 4096 is a circle */
    int *scroll[2];         /* the places of the two strips. They go around */
    int *target[2];         /* x and z of the place that the camera looks at */
    GsCOORDINATE2 *ground;  /* the system above the floor */
} SmoothArena;

void Smooth_Frame(int isCleared);
void Smooth_DrawArena(void (*draw)(void), const SmoothArena *arena);
void Smooth_Models(int isOn, int isEffect);
void Smooth_Place(int effect, int fighter, int age);
void Smooth_Group(int x, int y);
void Smooth_Slide(int number, int x, int y);
void Smooth_SlideEnd(void);
/* Null for PACKET: the next packet of the library. */
void Smooth_Part(void *packet, int number, int age);
/* The next packet of the library. A sprite with no width or no height has none. */
typedef enum { SMOOTH_IS_SPRITE, SMOOTH_IS_BAR, SMOOTH_IS_PAN, SMOOTH_IS_BOX } SmoothKind;
/* SPRITE is a GsSPRITE. Some files of the game have their own type for it. */
void Smooth_Sprite(const void *sprite, int number, int age, SmoothKind kind);
void Smooth_Box(int number, int age);
void Smooth_Pulse(int number, int row);
void Smooth_Scaled(const void *sprite, int number, int age, int x);
void Smooth_Fine(int x, int y);
void Smooth_Scene(void);

#define SMOOTH_FRAME(isCleared) Smooth_Frame(isCleared)
#define SMOOTH_FIGHTER(isOn) Smooth_Models(isOn, 0)
#define SMOOTH_MODEL(isOn) Smooth_Models(isOn, 1)
#define SMOOTH_PLACE(effect, fighter, age) Smooth_Place(effect, fighter, age)
#define SMOOTH_GROUP(x, y) Smooth_Group(x, y)
#define SMOOTH_PART(packet, number, age) Smooth_Part(packet, number, age)
#define SMOOTH_POLY(number, age) Smooth_Part((void *)0, number, age)
#define SMOOTH_SPRITE(sprite, number, age) Smooth_Sprite(sprite, number, age, SMOOTH_IS_SPRITE)
#define SMOOTH_BAR(sprite, number, age) Smooth_Sprite(sprite, number, age, SMOOTH_IS_BAR)
#define SMOOTH_SCENE() Smooth_Scene()
#define SMOOTH_SLIDE(number, x, y) Smooth_Slide(number, x, y)
#define SMOOTH_SLIDE_END() Smooth_SlideEnd()
#define SMOOTH_BOX(number, age) Smooth_Box(number, age)
#define SMOOTH_PULSE(number, row) Smooth_Pulse(number, row)
#define SMOOTH_FINE(x, y) Smooth_Fine(x, y)
#define SMOOTH_PAN(sprite, number, age) Smooth_Sprite(sprite, number, age, SMOOTH_IS_PAN)
#define SMOOTH_SCALED(sprite, number, age, x) Smooth_Scaled(sprite, number, age, x)
#define SMOOTH_ARENA(function)                                                        \
    do {                                                                              \
        SmoothArena arena = { &gBattleState[5], &gBattleState[10],                    \
                              { &gBattleState[11], &gBattleState[13] },               \
                              { &gCamLine.unkC, &gCamLine.unk14 }, &gModelCoords[3] }; \
        Smooth_DrawArena(function, &arena);                                           \
    } while (0)
#endif

#endif
