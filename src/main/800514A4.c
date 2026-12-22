#include "common.h"

void Shot_SetPath(s16 a0, s16 a1, s16 a2, s16 a3, s16 a4, s16 a5, u16 a6);
void Shot_LinkModel(u8 *data);
void Shot_InitView(s16 x, s16 y, s16 z);
#ifdef VERSION_JP
extern s32 D_80097DF8_jp;
#endif

/* US 0x800514A4 */
void Shot_Start(s16 a0, s16 a1, s16 a2, s16 a3, s16 a4, s16 a5, u16 a6, u8 *data) {
    Shot_SetPath(a0, a1, a2, a3, a4, a5, a6);
    Shot_LinkModel(data);
    Shot_InitView(a0, a1, a2);
#ifdef VERSION_JP
    D_80097DF8_jp = 0; /* JP clears its frame counter (JP 0x80097DF8). */
#endif
}
