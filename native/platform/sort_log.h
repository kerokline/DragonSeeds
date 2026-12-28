#ifndef SORT_LOG_H
#define SORT_LOG_H
/*
 * The log of the sprites, boxes, polygons and lines that the game draws (--sort-log).
 * tools/native/slide_report.py reads it and counts the parts that it can find again in the next picture
 * (docs/picture-pilots.md, "Step B0: count the pairs").
 *
 * The first line is "base ADDRESS": the address of SortLog_Start in this run. Then:
 *
 *   P PASS OVERLAY SCENE SMOOTH           a pass of the main loop ends. Its parts are the lines before this one
 *   KIND OBJECT CALLER X Y W H TEXTURE COLOR MARK
 *                                         a part. KIND is S, F, B, G or L (GsSortSprite, GsSortFastSprite, ...)
 *
 * SCENE and CALLER are the places in the code that called WIDE_SCENE and the library, and OBJECT is the address of
 * the object, or "stack". COLOR is blue, green and red. SMOOTH is 1 if the pass has the marks of a battle or a smooth
 * scene, and MARK is a SmoothMark (smooth_battle.h). They are 0 with no --smooth-battles yes. X and Y are places on
 * the screen. The file has no pixels and no text of the game.
 */
void SortLog_Start(const char *path);
/* The function Wide_Scene was called from CALLER. */
void SortLog_Scene(const void *caller);
/* A pass of the main loop ends. */
void SortLog_NextPass(void);
void SortLog_Close(void);

#endif
