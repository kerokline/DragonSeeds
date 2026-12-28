/*
 * The live dragon gallery (gallery.h): the player looks at each form, turns it and selects its movement.
 * The game draws the dragon at its own size, 30 times a second. The words are ours (ui_font.h).
 */
#include <stdio.h>
#include <stdlib.h>

#include "controller.h"
#include "gallery.h"
#include "picture_text.h"
#include "window.h"

#define FIRST_RAISED 1
#define FIRST_WILD 3
#define LAST_FORM 10
#define WILD 10 /* the species of a wild dragon is 10 more */

/* The distance of the camera. At the first one, all forms have room. The town map has 0x2800. */
#define FAR_START 0x2200
#define FAR_LEAST 0x1000
#define FAR_MOST 0x3400
#define FAR_STEP 0x80
#define TURN_START 0x850 /* as on the town map */
#define TURN_STEP 0x20
#define TURN_FULL 0x1000

#define LINE 11
#define MARGIN 10

static const PictureColor sBright = { { 255, 240, 176 } }, sText = { { 235, 238, 245 } }, sQuiet = { { 160, 172, 196 } };
static const unsigned char sBack[3] = { 40, 48, 64 };

static const struct {
    int species;
    const char *name;
} sFamilies[] = { { 0, "Saurian" }, { 1, "Winged" }, { 2, "Beetle" }, { 3, "Wasp" },
                  { 5, "Crustacean" }, { 6, "Natura" }, { 8, "Spirit" }, { 9, "Evil" } };

static const char *const sForms[LAST_FORM + 1] = { NULL, "Baby A", "Baby B", "Adult A", "Adult B", "Senior A1",
                                                    "Senior A2", "Senior B1", "Senior B2", "Mutant", "Super" };

/* The animations of docs/battle-files.md, "The motion block". 9 is the same as 3. */
static const struct {
    int number;
    const char *name;
} sMoves[] = { { 0, "Idle" }, { 1, "Advance" }, { 2, "Retreat" }, { 3, "Attack 1" }, { 11, "Attack 2" },
               { 4, "Special attack" }, { 5, "Reflect" }, { 6, "Wait" }, { 7, "Hit 1" }, { 10, "Hit 2" },
               { 8, "Fall" } };

#define COUNT(list) ((int)(sizeof(list) / sizeof(list)[0]))

static const GalleryGame *sGame;
static int sFamily, sForm = FIRST_RAISED, sIsWild, sMove;
static int sFar = FAR_START, sTurn = TURN_START;

static int Around(int value, int least, int most)
{
    return value < least ? most : value > most ? least : value;
}

static int Between(int value, int least, int most)
{
    return value < least ? least : value > most ? most : value;
}

static int FirstForm(void)
{
    return sIsWild ? FIRST_WILD : FIRST_RAISED;
}

/* 1 if there is another dragon to load. */
static int UseButtons(void)
{
    int family = sFamily, form = sForm, isWild = sIsWild;
    GalleryButtons buttons;

    sGame->read_buttons(&buttons);
    if (buttons.pressed & GALLERY_CIRCLE) {
        exit(0);
    }
    if (buttons.repeat & GALLERY_LEFT) {
        sForm = Around(sForm - 1, FirstForm(), LAST_FORM);
    } else if (buttons.repeat & GALLERY_RIGHT) {
        sForm = Around(sForm + 1, FirstForm(), LAST_FORM);
    } else if (buttons.repeat & GALLERY_UP) {
        sFamily = Around(sFamily - 1, 0, COUNT(sFamilies) - 1);
    } else if (buttons.repeat & GALLERY_DOWN) {
        sFamily = Around(sFamily + 1, 0, COUNT(sFamilies) - 1);
    } else if (buttons.pressed & GALLERY_SQUARE) {
        sIsWild = !sIsWild;
        sForm = Between(sForm, FirstForm(), LAST_FORM); /* there are no wild babies */
    }
    if (buttons.held & GALLERY_L1) {
        sFar = Between(sFar + FAR_STEP, FAR_LEAST, FAR_MOST);
    }
    if (buttons.held & GALLERY_R1) {
        sFar = Between(sFar - FAR_STEP, FAR_LEAST, FAR_MOST);
    }
    if (buttons.held & GALLERY_L2) {
        sTurn = (sTurn - TURN_STEP) & (TURN_FULL - 1);
    }
    if (buttons.held & GALLERY_R2) {
        sTurn = (sTurn + TURN_STEP) & (TURN_FULL - 1);
    }
    return family != sFamily || form != sForm || isWild != sIsWild;
}

static void Frame(void)
{
    static int length, picture;
    GalleryButtons buttons;

    if (UseButtons() || length == 0) {
        sGame->load(sFamilies[sFamily].species + (sIsWild ? WILD : 0), sForm);
        sMove = 0;
        length = sGame->set_motion(sMoves[sMove].number);
        picture = 0;
    }
    sGame->read_buttons(&buttons);
    if (buttons.pressed & GALLERY_CROSS) {
        sMove = Around(sMove + 1, 0, COUNT(sMoves) - 1);
        length = sGame->set_motion(sMoves[sMove].number);
        picture = 0;
    }
    if (picture >= length) {
        picture = 0;
    }
    sGame->place(sTurn, sFar);
    sGame->draw(picture++, sBack);
}

/* ---- The words ---- */

static void PutRight(DisplayPicture *picture, int y, const char *text, const PictureColor *color)
{
    PictureText_Put(picture, picture->width - MARGIN - PictureText_Width(text, 1), y, 1, text, color);
}

const DisplayPicture *Gallery_Picture(void)
{
    static DisplayPicture picture;
    char text[160];

    if (sGame == NULL) {
        return NULL;
    }
    Display_Read(&picture);
    if (picture.width == 0) {
        return &picture;
    }
    PictureText_Put(&picture, MARGIN, 8, 2, sFamilies[sFamily].name, &sBright);
    snprintf(text, sizeof(text), "%s%s", sForms[sForm], sIsWild ? ", wild" : "");
    PictureText_Put(&picture, MARGIN, 26, 1, text, &sText);
    snprintf(text, sizeof(text), "Form %d of %d", sForm - FirstForm() + 1, LAST_FORM - FirstForm() + 1);
    PutRight(&picture, 8, text, &sQuiet);
    PutRight(&picture, 8 + LINE, sMoves[sMove].name, &sText);

    snprintf(text, sizeof(text), "%s, %s: form    %s, %s: family    %s: %s", Window_ButtonLabel(BUTTON_LEFT),
             Window_ButtonLabel(BUTTON_RIGHT), Window_ButtonLabel(BUTTON_UP), Window_ButtonLabel(BUTTON_DOWN),
             Window_ButtonLabel(BUTTON_SQUARE), sIsWild ? "raised" : "wild");
    PictureText_Put(&picture, MARGIN, 216, 1, text, &sQuiet);
    snprintf(text, sizeof(text), "%s, %s: turn    %s, %s: distance    %s: movement    %s: back",
             Window_ButtonLabel(BUTTON_L2), Window_ButtonLabel(BUTTON_R2), Window_ButtonLabel(BUTTON_L1),
             Window_ButtonLabel(BUTTON_R1), Window_ButtonLabel(BUTTON_CROSS), Window_ButtonLabel(BUTTON_CIRCLE));
    PictureText_Put(&picture, MARGIN, 216 + LINE, 1, text, &sQuiet);
    return &picture;
}

void Gallery_StartView(const GalleryGame *game)
{
    sGame = game;
    Window_SetPictureFunction(Gallery_Picture);
    Window_EndWithEscape();
    game->take_over(Frame);
}
