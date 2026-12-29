#ifndef WINDOW_H
#define WINDOW_H
/*
 * The window of the player: the picture, the sound, the keyboard and the controllers of the host.
 * It is the part of the program that uses SDL and the time of the host. fine_card.h draws with the same graphics device.
 *
 * The settings of the player give the keys and the buttons (settings.h). F11 changes between the
 * window and the full screen. The input of the 2x speed mode turns the double speed on and off (Window_UseSpeedKey).
 */
#include <stddef.h>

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

/* Put NOTE in the title of the window, for a problem that does not stop the game. Call it before Window_Open. */
void Window_SetNote(const char *note);

/* Use SYNC in place of the setting. Call it before Window_Open and after Window_UseSettings. */
void Window_UseSync(ScreenSync sync);

/* A function that gives the picture for the next frame in place of the one of the GPU, or null
   (smooth_battle.h). It has the sides of Window_UseSides. */
void Window_SetPictureFunction(const DisplayPicture *(*function)(void));

/* Write a line to the file PATH for each vertical blank: the renderer of SDL, the picture, and where the time went
   (docs/performance.md). */
void Window_SetLog(const char *path);

/* The pass of the main loop and the overlay that the next lines of the log have. */
void Window_SetPass(unsigned int pass, const char *image);

/* The key and the controller button SETTINGS_2X_SPEED turn the double speed on and off (Clock_SetDouble). */
void Window_UseSpeedKey(void);

/* The program ends when the player presses Escape. */
void Window_EndWithEscape(void);

/* What the player presses for a button (the BUTTON_ bits of controller.h): the label of the button of the
   first controller of the host, or the name of the key if there is no controller. */
const char *Window_ButtonLabel(unsigned int button);

/*
 * The player writes a text with the keyboard. TEXT has the text at the start, and it changes with each key. It
 * takes ROOM bytes, and only the letters of the font (ASCII). The keys then do not press the buttons of the PS1.
 * Enter ends the entry, and Escape cancels it. The result of Window_StartEntry is 0 if there is no window.
 */
typedef enum { WINDOW_ENTRY_WAITS, WINDOW_ENTRY_DONE, WINDOW_ENTRY_CANCELED } WindowEntry;
int Window_StartEntry(char *text, size_t room);
WindowEntry Window_Entry(void);
void Window_StopEntry(void);

/*
 * One vertical blank: show the picture, wait for the time of the next one, and read the
 * buttons. Clock_SetHostFrame calls it. The program ends if the player closes the window.
 */
void Window_NextFrame(void);

#endif
