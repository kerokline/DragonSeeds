#ifndef SMOOTH_H
#define SMOOTH_H
/*
 * The smooth battles of the native build (docs/frame-rate.md, "The smooth battles").
 *
 * The game makes 30 pictures of a battle in one second. The native build can draw one more picture
 * between two of them. The game C tells here which parts of a picture this can move:
 *
 *   SMOOTH_FRAME(gNormalSpeed != 0);         a picture of the battle starts. Not 0: the game clears it
 *   SMOOTH_ARENA(Battle_DrawArena);          call this function, which draws a part of the arena
 *   SMOOTH_FIGHTER(1); ... SMOOTH_FIGHTER(0);   the models between the two are a fighter
 *
 * All other parts (the effects, the numbers and the bars) stay as the game drew them.
 *
 * PS1 build (PSX): SMOOTH_ARENA is only the call, and the others are nothing. So the retail code stays.
 *
 * Host build: the platform layer defines the functions (native/platform/smooth_battle.c).
 */
#ifdef PSX
#define SMOOTH_FRAME(isCleared)
#define SMOOTH_ARENA(function) function()
#define SMOOTH_FIGHTER(isOn)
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
void Smooth_Fighter(int isOn);

#define SMOOTH_FRAME(isCleared) Smooth_Frame(isCleared)
#define SMOOTH_FIGHTER(isOn) Smooth_Fighter(isOn)
#define SMOOTH_ARENA(function)                                                        \
    do {                                                                              \
        SmoothArena arena = { &gBattleState[5], &gBattleState[10],                    \
                              { &gBattleState[11], &gBattleState[13] },               \
                              { &gCamLine.unkC, &gCamLine.unk14 }, &gModelCoords[3] }; \
        Smooth_DrawArena(function, &arena);                                           \
    } while (0)
#endif

#endif
