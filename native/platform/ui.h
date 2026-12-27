#ifndef UI_H
#define UI_H
/*
 * The widgets of the launcher: our own, on the renderer of SDL3 (owner, 2026-12-24).
 *
 * The picture has 320 by 240 pixels, as the picture of the game, and each place and size here is in
 * these pixels. The window shows it larger. Each text is UTF-8. The font has the letters of ASCII,
 * and it shows a box for each other character.
 *
 * A page calls a function for each widget in each frame, between Ui_FrameBegin and Ui_FrameEnd. A
 * widget is known by its name, so two widgets of a page need different names. The arrow keys and
 * the d-pad go from one widget to the next. Enter, Space and the lower button of a controller use
 * it. The page has no code for this.
 */
#include <stddef.h>

#define UI_WIDTH 320
#define UI_HEIGHT 240
#define UI_LINE 10 /* from one line of text to the next */

typedef struct {
    unsigned char r, g, b;
} UiColor;

extern const UiColor gUiText, gUiQuiet, gUiAccent, gUiError;

/* HIDDEN is for a check: no window on the screen, and no use of the display. The program stops if
   it cannot open the window. */
void Ui_Open(const char *title, int hidden);
void Ui_Close(void);
/* Hide the window while the game runs, and show it again. */
void Ui_Show(int show);
/* A message in a dialog of the host. It also works with no window. */
void Ui_ErrorDialog(const char *title, const char *message);

/* Read the events, and wait for one for a short time. The result is 0 if the player closed the window. */
int Ui_FrameBegin(void);
void Ui_FrameEnd(void);

/* 1 in the frame when the player pressed Escape or the right button of a controller ("back"). */
int Ui_Back(void);
/* Another page is there: select its first widget, or the widget with this name. */
void Ui_NewPage(const char *widget);

/* ------------------------------------------------------------- the picture */

void Ui_Fill(int x, int y, int w, int h, UiColor color);
int Ui_TextWidth(const char *text);
/* A text on one line. With a WIDTH that is not 0, a longer text ends with "...". */
void Ui_Text(int x, int y, int width, const char *text, UiColor color);
/* A text in the middle of the picture. */
void Ui_TextCenter(int y, const char *text, UiColor color);
/* A text of many lines. The result is the y after the last line. */
int Ui_TextLines(int x, int y, int width, const char *text, UiColor color);
/* Large letters in the middle of the picture. SCALE is their size, and the color goes from TOP to BOTTOM. */
void Ui_Banner(int y, int scale, const char *text, UiColor top, UiColor bottom);
void Ui_Progress(int x, int y, int w, double part);

/* ------------------------------------------------------------- the widgets */

/* The result is 1 in the frame when the player uses it. LABEL is the text, and NAME is the name. */
int Ui_Button(const char *name, const char *label, int x, int y, int w);
/*
 * A button with the text LABELS[*value], which opens a list of the COUNT labels. The result is 1 in the
 * frame when *value changes. While the list is open, it lies over the page, and the other widgets do
 * nothing. Its rows are widgets, and their names are the labels. LABELS must stay in memory.
 */
int Ui_Select(const char *name, const char *const *labels, int count, int x, int y, int w, int *value);
/* A button that shows which page is open. */
int Ui_Tab(const char *name, int x, int y, int w, int isOpen);
/*
 * A slider for *value, from LEAST to MOST. TEXT shows the value at its right. The left and right keys change it by
 * STEP, and the mouse moves it. The result is 1 when a change ends, so that the page can save it.
 */
int Ui_Slider(const char *name, const char *text, int x, int y, int w, int least, int most, int step, int *value);
/* The player changes *on. The result is 1 in the frame of a change. */
int Ui_Check(const char *name, int x, int y, int *on);

/* ----------------------------------------------- the next key or button */

typedef enum { UI_CAPTURE_WAITS, UI_CAPTURE_DONE, UI_CAPTURE_CANCELED } UiCapture;

/*
 * Take the next key (SDL_Scancode), or the next controller button (SDL_GamepadButton, or a trigger
 * of settings.h). It does not go to the widgets. Escape cancels each capture. The other device cancels too:
 * a controller button cancels the capture of a key, and a key cancels that of a button. The mouse can
 * still use the widgets.
 */
void Ui_StartCapture(int isPad);
void Ui_StopCapture(void);
UiCapture Ui_Captured(int *input);

/* -------------------------------------------------------- the file dialog */

/* Show the dialog of the host for a disc file. The frames go on. */
void Ui_PickDisc(void);
/* 1 one time, when the player closed the dialog. PATH is empty if the player selected no file. The program
   prints a message and gives an empty path if the host has no dialog, and ERROR gets the cause. */
int Ui_Picked(char *path, size_t room, char *error, size_t errorRoom);

/* --------------------------------------------------------------- the check */

/* These work only with a hidden window. The launcher reads its steps from a file (launcher.h). */
void Ui_TestPress(const char *widget);   /* use a widget in the next frame */
int Ui_TestPressWaits(void);             /* 1 if the last frame did not have this widget */
int Ui_TestKey(const char *key);         /* press a key and let it go. 0: no such key */
int Ui_TestPad(int button);              /* the same for a controller button */
void Ui_TestClick(int x, int y);           /* press the mouse button and let it go */
void Ui_TestPick(const char *path);      /* the answer to the file dialog */
int Ui_TestPicking(void);                /* 1 if the dialog waits */
int Ui_TestSaw(const char *text);        /* 1 if the last frame had this text */
const char *Ui_TestFocus(void);          /* the name of the selected widget */
void Ui_TestShot(const char *path);      /* write the last frame to a PNG file */
void Ui_TestPrint(void);                 /* print each text of the last frame */

#endif
