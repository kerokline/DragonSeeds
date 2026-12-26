#ifndef WIDE_SELECT_H
#define WIDE_SELECT_H
/*
 * The selection of the wide picture. include/wide.h has its use in the game C.
 *
 * With no selection, the picture is the retail one, 320 x 240. So a compare with the PS1 game
 * needs no option. Only the battles and the scenes of the town use the more columns. All other parts
 * of the game leave them black.
 */
enum { WIDE_4_3, WIDE_16_10, WIDE_16_9, WIDE_21_9, WIDE_RATIOS };

/* "4:3", "16:10", "16:9" or "21:9". The result of Wide_FromName is -1 for another name. */
const char *Wide_Name(int ratio);
int Wide_FromName(const char *name);

/* The more columns at each side of the picture of a ratio. */
int Wide_RatioColumns(int ratio);

/* Select a ratio. Call it before the first load of an overlay. */
void Wide_Select(int ratio);

/* The columns at each side of the picture of the window. They are there in each part of the
   game, also where Wide_Columns gives 0. */
int Wide_PictureColumns(void);

#endif
