#ifndef CRT_H
#define CRT_H
/*
 * The CRT filter of the window: the picture of an old television, with scan lines, dark corners and
 * a short trail of light. It is CRT-SatPixie (NOTICE), and it runs on the graphics device.
 *
 * It needs a device with Vulkan or Direct3D 12. SDL_Renderer still draws, with our shaders (SDL_GPURenderState).
 */
#include <SDL3/SDL.h>

#include "settings.h"

/* A renderer for WINDOW that can use the filter, or null if this host has none (SDL_GetError). The filter
   uses the CRT options of SETTINGS. DEVICE is the device of fine_card.h, or null for a new one. */
SDL_Renderer *Crt_CreateRenderer(SDL_Window *window, const Settings *settings, SDL_GPUDevice *device);

/* Draw PICTURE, which has WIDTH x HEIGHT pixels, to PLACE of the window. The place has SCREEN_WIDTH x
   SCREEN_HEIGHT pixels on the screen. The result is false if the host cannot draw now. */
bool Crt_Draw(SDL_Texture *picture, int width, int height, const SDL_FRect *place, float screenWidth,
              float screenHeight);

/* Free all parts of the filter. Call it before the renderer goes away. */
void Crt_Close(void);

#endif
