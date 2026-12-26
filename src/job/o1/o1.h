#ifndef O1_H
#define O1_H

/* What JOB/O1.X defines: its types, its data and its functions. Objects and
   functions of the exe are declared in the C files that use them. */

#include "common.h"
#include "disc_types.h"
#include "layout.h"

typedef struct {
    s16 x, y, w, h;
} Rect16;
LAYOUT_SIZE(Rect16, 8);

/* The state of the dialogue window. */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18; /* gDlgTextDone: -1 when the text is done */
    s32 unk1C; /* gDlgPageWait: 1 while a page waits for a button */
    s32 unk20;
} DlgWork;
LAYOUT_SIZE(DlgWork, 0x24);
LAYOUT_OFFSET(DlgWork, unk18, 0x18);
LAYOUT_OFFSET(DlgWork, unk1C, 0x1C);

/* The number of codes in gStoryText, with the end code. */
#ifdef VERSION_JP
#define STORY_TEXT_LEN 235
#else
#define STORY_TEXT_LEN 293
#endif

extern Glyph gStoryText[STORY_TEXT_LEN];
extern Rect16 gPictureRects[11];
extern u8 D_8009E704[4];
extern DlgWork gDlgWork;
extern u8 D_8009E72C[4];
extern s32 gStorySceneStep;
extern u8 D_8009E734[4];
extern s32 gStoryVars[15];

void Story_RunAfterBattle(void);
void Dlg_DrawPages(u16 *text, s16 x, s16 y);
void Dlg_Reset(void);
void Dlg_DrawPageIcon(s32 arg0);
void Dlg_AnimateFace(s32 arg0);

#endif
