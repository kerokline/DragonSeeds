#ifndef REFRESH_H
#define REFRESH_H
/*
 * The refreshes of the screen, as the driver of the graphics card tells them. Only Windows has this now.
 *
 * A thread waits for each refresh and keeps a clock from them. DwmGetCompositionTimingInfo tells a refresh too, but its times
 * are wrong in some runs (docs/performance.md, "Screen sync").
 */
#include <stdbool.h>

#include <SDL3/SDL.h>

typedef struct {
    double at, time;           /* the last refresh, and the time between two: nanoseconds of SDL_GetTicksNS */
    unsigned long long number; /* of the last refresh, from the start of the program */
} Refresh;

/* Follow the screen that has WINDOW. The screen has about RATE refreshes in one second. A second call goes to the new screen.
   The result is false if the host does not tell the refreshes. */
bool Refresh_Follow(SDL_Window *window, double rate);

/* The result is false if the screen gives no refresh now, for example when it is off. */
bool Refresh_Read(Refresh *refresh);

#endif
