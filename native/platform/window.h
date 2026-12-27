#ifndef WINDOW_H
#define WINDOW_H
/*
 * The window of the player: the picture, the sound, the keyboard and the controllers of the host.
 * It is the only part of the program that uses SDL and the time of the host.
 *
 * The settings of the player give the keys and the buttons (settings.h). F11 changes between the
 * window and the full screen.
 */
#include "display.h"
#include "settings.h"

/* Use these settings from the start. Call it before Window_Open. Without it, the window uses the
   default settings. */
void Window_UseSettings(const Settings *settings);

/* Show the picture with COLUMNS more columns at each side (display.h). Call it before Window_Open. */
void Window_UseSides(int columns);

/*
 * Open the window. With HAS_CONTROLLERS, the host gives the buttons: the keyboard and the
 * first controller are port 1, and the second controller is port 2. Without it, this part
 * does not change the ports, and an input file can give the buttons.
 * From here, Platform_Stop also shows its message in a dialog.
 */
void Window_Open(int hasControllers);

/* A function that gives the picture for the next frame in place of the one of the GPU, or null
   (smooth_battle.h). It has the sides of Window_UseSides. */
void Window_SetPictureFunction(const DisplayPicture *(*function)(void));

/* The program ends when the player presses Escape. */
void Window_EndWithEscape(void);

/* What the player presses for a button (the BUTTON_ bits of controller.h): the label of the button of the
   first controller of the host, or the name of the key if there is no controller. */
const char *Window_ButtonLabel(unsigned int button);

/*
 * One vertical blank: show the picture, wait for the time of the next one, and read the
 * buttons. Clock_SetHostFrame calls it. The program ends if the player closes the window.
 */
void Window_NextFrame(void);

#endif
