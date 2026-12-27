#ifndef WIDE_FIELD_H
#define WIDE_FIELD_H
/*
 * The sides of the field before the first battle (docs/widescreen.md, "The field of the first battle").
 */
#include "gpu.h"

#define FIELD_LINES 240
#define FIELD_SIDE_MAX 96 /* the backdrop has this number of columns at each side of the picture */

/* Make the pixels of COLUMNS columns at each side, in the form of gGpuSides. The picture of the field must be in
   the VRAM, where Tim_LoadBackground puts it. */
void WideField_Make(unsigned short sides[FIELD_LINES][2 * GPU_SIDE_MAX], int columns);

#endif
