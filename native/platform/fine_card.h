#ifndef FINE_CARD_H
#define FINE_CARD_H
/*
 * The fine pictures on the graphics card (docs/frame-rate.md, "The graphics card"). It is a drawer of gpu.h: it makes
 * triangles from the commands of the PS1, and the card draws them with the shaders of native/shaders/. It uses the GPU
 * interface of SDL3, on Vulkan or on Direct3D 12. The CPU (gpu.c) stays the reference, and it draws after an error here.
 *
 * "Card" is a graphics card in this file. The memory card of the PS1 is card_file.h.
 *
 * Threads: FineCard_Start is for the thread of the window, before the renderer starts. The drawer is for the thread of the
 * renderer. All other functions are for the thread of the window. The pictures have a count of their users, and a
 * picture with a user does not change. A lock protects these counts.
 */
#include <SDL3/SDL.h>

#include "gpu.h"
#include "settings.h"

/* Open the graphics card. It also starts the video part of SDL. Without HAS_WINDOW, this computer can be without a screen. The result is false if the card cannot draw the pictures
   (SDL_GetError), and always with GRAPHICS_PROCESSOR. */
bool FineCard_Start(Graphics graphics, bool hasWindow);

/* The program ends. Wait for the picture that the renderer draws, and start no other. Call it before SDL_Quit. */
void FineCard_Stop(void);

/* Free all parts. The renderer must be at its end, so only a test uses it. */
void FineCard_Close(void);

/* The names for the player, or null if there is no card. */
const char *FineCard_Interface(void); /* "Vulkan" */
const char *FineCard_Name(void);      /* the name of the card */

SDL_GPUDevice *FineCard_Device(void); /* null before FineCard_Start and after FineCard_Close */
const GpuFineDrawer *FineCard_Drawer(void); /* null with no card */

/* The device had an error. The renderer goes on with the CPU, and the window must stop its use of the device. */
bool FineCard_HasFailed(void);
void FineCard_Fail(const char *reason); /* the window saw the error. A test uses it too */

/* One more user of TEXTURE, and one user less. */
void FineCard_Keep(FineTexture *texture);
void FineCard_Release(FineTexture *texture); /* it can be null */

SDL_GPUTexture *FineCard_Texture(const FineTexture *texture);

/* A picture with one pixel for each pixel of the PS1: the mean of those of TEXTURE. The caller must release it.
   Null after an error. */
FineTexture *FineCard_Shrink(FineTexture *texture);

/* Copy the picture to PIXELS, in the form of DisplayPicture.fine. It waits for the card, so only a test and a file use it. */
bool FineCard_Read(const FineTexture *texture, unsigned int *pixels);

#endif
