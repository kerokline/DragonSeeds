#include "common.h"

extern s16 gFxSizeClass[];
extern u16 gFxHitScale[];
extern s16 gFxAction[][2];
extern s16 gFxActionPrev[][2];
extern s16 gFxOn[][2];
extern s16 gFxChargeTimer[];
extern s16 D_800EC1F8[];
extern s16 D_800EC6F8[][2];
extern s16 D_800EB870[];
extern s16 gFxFrame[];
extern s16 gFxDone[][2];
extern s16 D_800ED67C[];
extern s16 D_800ED774[];
extern s16 D_800ED00C[];
extern s16 D_800ED580[];
extern s16 D_800EBEA8[];
extern s16 D_800EDAD4[];
extern s16 D_800ECB48[];
extern s16 gFxCritical[];

/* US 0x8009E698 */
void Fx_StartEffects(s32 arg0) {
    s16 bits[2];
    s16 i;
    s16 a;
    s16 b;
    s16 j;

    bits[0] = arg0 & 1;
    bits[1] = arg0 & 2;
    for (i = 0; i < 2; i++) {
        if (gFxSizeClass[i] == 0) {
            gFxHitScale[i] = 0;
        } else if (gFxSizeClass[i] == 3) {
            gFxHitScale[i] = 0x200;
        } else {
            gFxHitScale[i] = 0x100;
        }
    }
    for (i = 0; i < 2; i++) {
        j = i == 0;
        if (gFxAction[0][i] == 1 || gFxActionPrev[0][i] == 1) {
            if (gFxAction[0][i] != 1) {
                gFxOn[2][i] = 0;
                gFxOn[1][i] = 0;
                gFxOn[6][i] = 0;
                gFxChargeTimer[i] = 0;
                D_800ED67C[i] = 0;
                D_800EC1F8[i] = 0;
                gFxActionPrev[0][i] = 0;
                D_800EC6F8[0][i] = 1;
                D_800EB870[i] = 1;
                gFxOn[11][i] = 0;
                gFxOn[15][i] = 0;
                gFxOn[18][i] = 0;
                gFxOn[21][i] = 0;
                gFxOn[24][i] = 0;
            } else {
                gFxActionPrev[0][i] = 1;
                if (gFxFrame[i] == 0) {
                    D_800EC6F8[0][i] = 0;
                    D_800EB870[i] = 0;
                    gFxDone[2][i] = 0;
                    gFxDone[6][i] = 0;
                    gFxDone[1][i] = 0;
                    gFxDone[11][i] = 0;
                    gFxDone[15][i] = 0;
                    gFxDone[18][i] = 0;
                    gFxDone[21][i] = 0;
                    gFxDone[24][i] = 0;
                    gFxOn[2][i] = 1;
                } else if (gFxFrame[i] == 0x25) {
                    gFxOn[1][i] = 1;
                } else if (gFxFrame[i] == 0x32) {
                    if (bits[j] == 0) {
                        gFxOn[6][i] = gFxHitScale[i] + 2;
                    }
                }
                if (bits[j] == 0) {
                    if (gFxDone[2][i] == 1 && gFxDone[6][i] == 1) {
                        gFxAction[0][i] = 0;
                        D_800EC6F8[0][i] = 1;
                        D_800EB870[i] = 1;
                        gFxActionPrev[0][i] = 0;
                    }
                } else {
                    if (gFxDone[2][i] == 1 && gFxDone[1][i] == 1) {
                        gFxAction[0][i] = 0;
                        D_800EC6F8[0][i] = 1;
                        D_800EB870[i] = 1;
                        gFxActionPrev[0][i] = 0;
                    }
                }
            }
        } else if (gFxAction[0][i] == 2 || gFxActionPrev[0][i] == 2) {
            if (gFxAction[0][i] != 2) {
                gFxOn[2][i] = 0;
                gFxOn[1][i] = 0;
                gFxOn[6][i] = 0;
                gFxChargeTimer[i] = 0;
                D_800ED67C[i] = 0;
                D_800EC1F8[i] = 0;
                gFxActionPrev[0][i] = 0;
                D_800EC6F8[0][i] = 1;
                D_800EB870[i] = 1;
                gFxOn[11][i] = 0;
                gFxOn[15][i] = 0;
                gFxOn[18][i] = 0;
                gFxOn[21][i] = 0;
                gFxOn[24][i] = 0;
            } else {
                gFxActionPrev[0][i] = 2;
                if (gFxFrame[i] == 0) {
                    gFxDone[6][i] = 0;
                    gFxDone[1][i] = 0;
                    D_800EC6F8[0][i] = 0;
                    D_800EB870[i] = 0;
                    gFxOn[2][i] = 1;
                    gFxDone[1][i] = 0;
                    gFxDone[11][i] = 0;
                    gFxDone[15][i] = 0;
                    gFxDone[18][i] = 0;
                    gFxDone[21][i] = 0;
                    gFxDone[24][i] = 0;
                } else if (gFxFrame[i] == 0x25) {
                    gFxOn[1][i] = 2;
                }
                if (gFxFrame[i] == 0x2F) {
                    gFxOn[7][i] = 1;
                } else if (gFxFrame[i] == 0x4A) {
                    gFxOn[6][i] = gFxHitScale[i] + 1;
                }
                if (gFxDone[6][i] == 1 && gFxDone[1][i] == 1) {
                    gFxAction[0][i] = 0;
                    D_800EC6F8[0][i] = 1;
                    D_800EB870[i] = 1;
                    gFxActionPrev[0][i] = 0;
                }
            }
        } else if (gFxAction[0][i] == 3 || gFxActionPrev[0][i] == 3) {
            if (gFxAction[0][i] != 3) {
                gFxOn[2][i] = 0;
                gFxActionPrev[0][i] = 0;
                gFxChargeTimer[i] = 0;
                D_800EC6F8[0][i] = 1;
                D_800EB870[i] = 1;
                gFxOn[11][i] = 0;
            } else {
                gFxActionPrev[0][i] = 3;
                if (gFxFrame[i] == 0) {
                    gFxDone[2][i] = 0;
                    D_800EC6F8[0][i] = 0;
                    D_800EB870[i] = 0;
                    gFxDone[11][i] = 0;
                    gFxOn[2][i] = 4;
                }
                if (gFxDone[2][i] == 1) {
                    gFxAction[0][i] = 0;
                    D_800EC6F8[0][i] = 1;
                    D_800EB870[i] = 1;
                    gFxActionPrev[0][i] = 0;
                }
            }
        } else if (gFxAction[0][i] == 4 || gFxActionPrev[0][i] == 4) {
            if (gFxAction[0][i] != 4) {
                gFxOn[2][i] = 0;
                gFxOn[1][i] = 0;
                gFxOn[7][i] = 0;
                gFxChargeTimer[i] = 0;
                D_800ED67C[i] = 0;
                D_800ED774[i] = 0;
                gFxActionPrev[0][i] = 0;
                D_800EC6F8[0][i] = 1;
                D_800EB870[i] = 1;
                gFxOn[11][i] = 0;
                gFxOn[18][i] = 0;
                gFxOn[21][i] = 0;
                gFxOn[24][i] = 0;
            } else {
                gFxActionPrev[0][i] = 4;
                if (gFxFrame[i] == 0) {
                    gFxDone[7][i] = 0;
                    gFxDone[1][i] = 0;
                    D_800EC6F8[0][i] = 0;
                    D_800EB870[i] = 0;
                    gFxOn[2][i] = 1;
                    gFxDone[11][i] = 0;
                    gFxDone[18][i] = 0;
                    gFxDone[21][i] = 0;
                    gFxDone[24][i] = 0;
                } else if (gFxFrame[i] == 0x25) {
                    gFxOn[1][i] = 4;
                } else if (gFxFrame[i] == 0x2F) {
                    gFxOn[7][i] = 1;
                }
                if (gFxDone[1][i] == 1 && gFxDone[7][i] == 1) {
                    gFxAction[0][i] = 0;
                    D_800EC6F8[0][i] = 1;
                    D_800EB870[i] = 1;
                    gFxActionPrev[0][i] = 0;
                }
            }
        }
        /* slot 1 */
        else if (gFxAction[1][i] == 1 || gFxActionPrev[1][i] == 1) {
            if (gFxAction[1][i] != 1) {
                gFxOn[2][i] = 0;
                gFxOn[4][i] = 0;
                gFxOn[6][i] = 0;
                gFxChargeTimer[i] = 0;
                D_800ED00C[i] = 0;
                D_800EC1F8[i] = 0;
                gFxActionPrev[1][i] = 0;
                D_800EC6F8[1][i] = 1;
                D_800EB870[i] = 1;
                gFxOn[12][i] = 0;
                gFxOn[19][i] = 0;
                gFxOn[22][i] = 0;
                gFxOn[25][i] = 0;
                gFxOn[16][i] = 0;
            } else {
                gFxActionPrev[1][i] = 1;
                if (gFxFrame[i] == 0) {
                    gFxDone[4][i] = 0;
                    gFxDone[6][i] = 0;
                    D_800EC6F8[1][i] = 0;
                    D_800EB870[i] = 0;
                    gFxOn[2][i] = 2;
                    gFxDone[12][i] = 0;
                    gFxDone[19][i] = 0;
                    gFxDone[22][i] = 0;
                    gFxDone[25][i] = 0;
                    gFxDone[16][i] = 0;
                } else if (gFxFrame[i] == 0x25) {
                    gFxOn[4][i] = 1;
                }
                if (bits[j] == 0) {
                    if (gFxFrame[i] == 0x32) {
                        gFxOn[6][i] = gFxHitScale[i] + 4;
                    }
                    if (gFxDone[4][i] == 1 && gFxDone[6][i] == 1) {
                        gFxAction[1][i] = 0;
                        D_800EC6F8[1][i] = 1;
                        D_800EB870[i] = 1;
                        gFxActionPrev[1][i] = 0;
                    }
                } else {
                    if (gFxDone[4][i] == 1 && gFxFrame[i] >= 0x32) {
                        gFxAction[1][i] = 0;
                        D_800EC6F8[1][i] = 1;
                        D_800EB870[i] = 1;
                        gFxActionPrev[1][i] = 0;
                    }
                }
            }
        } else if (gFxAction[1][i] == 2 || gFxActionPrev[1][i] == 2) {
            if (gFxAction[1][i] != 2) {
                gFxOn[2][i] = 0;
                gFxOn[4][i] = 0;
                gFxOn[7][i] = 0;
                gFxOn[6][i] = 0;
                gFxChargeTimer[i] = 0;
                D_800ED00C[i] = 0;
                D_800EC1F8[i] = 0;
                D_800ED774[i] = 0;
                gFxActionPrev[1][i] = 0;
                D_800EC6F8[1][i] = 1;
                D_800EB870[i] = 1;
                gFxOn[12][i] = 0;
                gFxOn[19][i] = 0;
                gFxOn[22][i] = 0;
                gFxOn[25][i] = 0;
                gFxOn[16][i] = 0;
            } else {
                gFxActionPrev[1][i] = 2;
                if (gFxFrame[i] == 0) {
                    gFxDone[4][i] = 0;
                    gFxDone[6][i] = 0;
                    D_800EC6F8[1][i] = 0;
                    D_800EB870[i] = 0;
                    gFxOn[2][i] = 2;
                    gFxDone[12][i] = 0;
                    gFxDone[19][i] = 0;
                    gFxDone[22][i] = 0;
                    gFxDone[25][i] = 0;
                    gFxDone[16][i] = 0;
                } else if (gFxFrame[i] == 0x25) {
                    gFxOn[4][i] = 2;
                } else if (gFxFrame[i] == 0x2F) {
                    gFxOn[7][i] = 2;
                } else if (gFxFrame[i] == 0x4A) {
                    gFxOn[6][i] = gFxHitScale[i] + 3;
                }
                if (gFxDone[4][i] == 1 && gFxDone[6][i] == 1) {
                    gFxAction[1][i] = 1;
                    D_800EC6F8[1][i] = 1;
                    D_800EB870[i] = 1;
                    gFxActionPrev[1][i] = 0;
                }
            }
        } else if (gFxAction[1][i] == 3 || gFxActionPrev[1][i] == 3) {
            if (gFxAction[1][i] != 3) {
                gFxOn[2][i] = 0;
                gFxChargeTimer[i] = 0;
                gFxActionPrev[1][i] = 0;
                D_800EC6F8[1][i] = 1;
                D_800EB870[i] = 1;
                gFxOn[12][i] = 0;
            } else {
                gFxActionPrev[1][i] = 3;
                if (gFxFrame[i] == 0) {
                    gFxDone[2][i] = 0;
                    D_800EC6F8[1][i] = 0;
                    D_800EB870[i] = 0;
                    gFxDone[12][i] = 0;
                    gFxOn[2][i] = 4;
                }
                if (gFxDone[2][i] == 1) {
                    gFxAction[1][i] = 0;
                    D_800EC6F8[1][i] = 1;
                    D_800EB870[i] = 1;
                    gFxActionPrev[1][i] = 0;
                }
            }
        } else if (gFxAction[1][i] == 4 || gFxActionPrev[1][i] == 4) {
            if (gFxAction[1][i] != 4) {
                gFxOn[2][i] = 0;
                gFxOn[4][i] = 0;
                gFxOn[7][i] = 0;
                gFxChargeTimer[i] = 0;
                D_800ED00C[i] = 0;
                D_800ED774[i] = 0;
                gFxActionPrev[1][i] = 0;
                D_800EC6F8[1][i] = 1;
                D_800EB870[i] = 1;
                gFxOn[12][i] = 0;
                gFxOn[19][i] = 0;
                gFxOn[22][i] = 0;
                gFxOn[25][i] = 0;
            } else {
                gFxActionPrev[1][i] = 4;
                if (gFxFrame[i] == 0) {
                    gFxDone[7][i] = 0;
                    gFxDone[2][i] = 0;
                    D_800EC6F8[1][i] = 0;
                    D_800EB870[i] = 0;
                    gFxDone[12][i] = 0;
                    gFxDone[19][i] = 0;
                    gFxDone[22][i] = 0;
                    gFxDone[25][i] = 0;
                    gFxOn[2][i] = 2;
                } else if (gFxFrame[i] == 0x25) {
                    gFxOn[4][i] = 4;
                } else if (gFxFrame[i] == 0x2F) {
                    gFxOn[7][i] = 2;
                }
                if (gFxDone[2][i] == 1 && gFxDone[7][i] == 1) {
                    gFxAction[1][i] = 0;
                    D_800EC6F8[1][i] = 1;
                    D_800EB870[i] = 1;
                    gFxActionPrev[1][i] = 0;
                }
            }
        }
        /* slot 2 */
        else if (gFxAction[2][i] == 1 || gFxActionPrev[2][i] == 1) {
            if (gFxAction[2][i] != 1) {
                gFxOn[2][i] = 0;
                gFxOn[5][i] = 0;
                gFxOn[6][i] = 0;
                gFxChargeTimer[i] = 0;
                D_800ED580[i] = 0;
                D_800EC1F8[i] = 0;
                gFxActionPrev[2][i] = 0;
                D_800EC6F8[2][i] = 1;
                D_800EB870[i] = 1;
                gFxOn[13][i] = 0;
                gFxOn[17][i] = 0;
                gFxOn[20][i] = 0;
                gFxOn[23][i] = 0;
                gFxOn[26][i] = 0;
            } else {
                gFxActionPrev[2][i] = 1;
                if (gFxFrame[i] == 0) {
                    gFxDone[5][i] = 0;
                    gFxDone[6][i] = 0;
                    D_800EC6F8[2][i] = 0;
                    D_800EB870[i] = 0;
                    gFxDone[13][i] = 0;
                    gFxDone[17][i] = 0;
                    gFxDone[20][i] = 0;
                    gFxDone[23][i] = 0;
                    gFxDone[26][i] = 0;
                    gFxOn[2][i] = 3;
                } else if (gFxFrame[i] == 0x25) {
                    gFxOn[5][i] = 1;
                }
                if (bits[j] == 0) {
                    if (gFxFrame[i] == 0x32) {
                        gFxOn[6][i] = gFxHitScale[i] + 6;
                    }
                    if (gFxDone[5][i] == 1 && gFxDone[6][i] == 1) {
                        gFxAction[2][i] = 0;
                        D_800EC6F8[2][i] = 1;
                        D_800EB870[i] = 1;
                        gFxActionPrev[2][i] = 0;
                    }
                } else {
                    if (gFxDone[5][i] == 1 && gFxFrame[i] >= 0x26) {
                        gFxAction[2][i] = 0;
                        D_800EC6F8[2][i] = 1;
                        D_800EB870[i] = 1;
                        gFxActionPrev[2][i] = 0;
                    }
                }
            }
        } else if (gFxAction[2][i] == 2 || gFxActionPrev[2][i] == 2) {
            if (gFxAction[2][i] != 2) {
                gFxOn[2][i] = 0;
                gFxOn[5][i] = 0;
                gFxOn[8][i] = 0;
                gFxOn[6][i] = 0;
                gFxChargeTimer[i] = 0;
                D_800ED580[i] = 0;
                D_800EBEA8[i] = 0;
                D_800EC1F8[i] = 0;
                gFxActionPrev[2][i] = 0;
                D_800EC6F8[2][i] = 1;
                D_800EB870[i] = 1;
                gFxOn[13][i] = 0;
                gFxOn[17][i] = 0;
                gFxOn[20][i] = 0;
                gFxOn[23][i] = 0;
                gFxOn[26][i] = 0;
            } else {
                gFxActionPrev[2][i] = 2;
                if (gFxFrame[i] == 0) {
                    gFxDone[5][i] = 0;
                    gFxDone[6][i] = 0;
                    D_800EC6F8[2][i] = 0;
                    D_800EB870[i] = 0;
                    gFxOn[2][i] = 3;
                    gFxDone[13][i] = 0;
                    gFxDone[17][i] = 0;
                    gFxDone[20][i] = 0;
                    gFxDone[23][i] = 0;
                    gFxDone[26][i] = 0;
                } else if (gFxFrame[i] == 0x25) {
                    gFxOn[5][i] = 2;
                } else if (gFxFrame[i] == 0x2F) {
                    gFxOn[8][i] = 3;
                } else if (gFxFrame[i] == 0x4A) {
                    gFxOn[6][i] = gFxHitScale[i] + 5;
                }
                if (gFxDone[5][i] == 1 && gFxDone[6][i] == 1) {
                    gFxAction[2][i] = 0;
                    D_800EC6F8[2][i] = 1;
                    D_800EB870[i] = 1;
                    gFxActionPrev[2][i] = 0;
                }
            }
        } else if (gFxAction[2][i] == 3 || gFxActionPrev[2][i] == 3) {
            if (gFxAction[2][i] != 3) {
                gFxOn[2][i] = 0;
                gFxChargeTimer[i] = 0;
                gFxActionPrev[2][i] = 0;
                D_800EC6F8[2][i] = 1;
                D_800EB870[i] = 1;
                gFxOn[13][i] = 0;
            } else {
                gFxActionPrev[2][i] = 3;
                if (gFxFrame[i] == 0) {
                    gFxDone[2][i] = 0;
                    D_800EC6F8[2][i] = 0;
                    D_800EB870[i] = 0;
                    gFxDone[13][i] = 0;
                    gFxOn[2][i] = 4;
                }
                if (gFxDone[2][i] == 1) {
                    gFxAction[2][i] = 0;
                    D_800EC6F8[2][i] = 1;
                    D_800EB870[i] = 1;
                    gFxActionPrev[2][i] = 0;
                }
            }
        } else if (gFxAction[2][i] == 4 || gFxActionPrev[2][i] == 4) {
            if (gFxAction[2][i] != 4) {
                gFxOn[2][i] = 0;
                gFxOn[5][i] = 0;
                gFxOn[8][i] = 0;
                gFxChargeTimer[i] = 0;
                D_800ED580[i] = 0;
                D_800ED774[i] = 0;
                gFxActionPrev[2][i] = 0;
                D_800EC6F8[2][i] = 1;
                D_800EB870[i] = 1;
                gFxOn[13][i] = 0;
                gFxOn[20][i] = 0;
                gFxOn[23][i] = 0;
                gFxOn[26][i] = 0;
            } else {
                gFxActionPrev[2][i] = 4;
                if (gFxFrame[i] == 0) {
                    gFxDone[8][i] = 0;
                    gFxDone[2][i] = 0;
                    D_800EC6F8[2][i] = 0;
                    D_800EB870[i] = 0;
                    gFxDone[13][i] = 0;
                    gFxDone[20][i] = 0;
                    gFxDone[23][i] = 0;
                    gFxDone[26][i] = 0;
                    gFxOn[2][i] = 3;
                } else if (gFxFrame[i] == 0x25) {
                    gFxOn[5][i] = 4;
                } else if (gFxFrame[i] == 0x2F) {
                    gFxOn[8][i] = 3;
                }
                if (gFxDone[2][i] == 1 && gFxDone[8][i] == 1) {
                    gFxAction[2][i] = 0;
                    D_800EC6F8[2][i] = 1;
                    D_800EB870[i] = 1;
                    gFxActionPrev[2][i] = 0;
                }
            }
        }
        /* slot 3 and 5 */
        else {
            a = gFxAction[3][i];
            if ((a & 1) || ((b = gFxActionPrev[3][i]) & 1)) {
                if (!(a & 1)) {
                    gFxOn[10][i] = 0;
                    gFxOn[9][i] = 0;
                    D_800EDAD4[i] = 0;
                    D_800ECB48[i] = 0;
                    gFxActionPrev[3][i] = 0;
                    D_800EC6F8[3][i] = 1;
                    D_800EB870[i] = 1;
                    gFxCritical[i] = 0;
                } else {
                    gFxActionPrev[3][i] = 1;
                    if (gFxFrame[i] == 0) {
                        gFxDone[10][i] = 0;
                        gFxDone[9][i] = 0;
                        D_800EC6F8[3][i] = 0;
                        D_800EB870[i] = 0;
                        gFxOn[10][i] = 1;
                        if (gFxAction[3][i] == 3) {
                            gFxCritical[i] = 1;
                        } else {
                            gFxCritical[i] = 0;
                        }
                    }
                    if (bits[j] == 0) {
                        if (gFxFrame[i] == 10) {
                            gFxOn[9][i] = 1;
                            if (gFxCritical[i] != 0) {
                                gFxOn[27][j] = 1;
                            }
                        }
                        if (gFxDone[9][i] == 1 && gFxDone[10][i] == 1) {
                            gFxAction[3][i] = 0;
                            D_800EC6F8[3][i] = 1;
                            D_800EB870[i] = 1;
                            gFxActionPrev[3][i] = 0;
                            gFxCritical[i] = 0;
                        }
                    } else {
                        if (gFxDone[10][i] == 1) {
                            gFxAction[3][i] = 0;
                            D_800EC6F8[3][i] = 1;
                            D_800EB870[i] = 1;
                            gFxActionPrev[3][i] = 0;
                        }
                    }
                }
            } else if (a == 2 || b == 2) {
                if (a != 2) {
                    gFxOn[10][i] = 0;
                    D_800ECB48[i] = 0;
                    gFxActionPrev[3][i] = 0;
                    D_800EC6F8[3][i] = 1;
                    D_800EB870[i] = 1;
                } else {
                    gFxActionPrev[3][i] = 2;
                    if (gFxFrame[i] == 0) {
                        gFxDone[10][i] = 0;
                        D_800EC6F8[3][i] = 0;
                        D_800EB870[i] = 0;
                        gFxOn[10][i] = 2;
                    }
                    if (gFxDone[10][i] == 1) {
                        gFxAction[3][i] = 0;
                        D_800EC6F8[3][i] = 1;
                        D_800EB870[i] = 1;
                        gFxActionPrev[3][i] = 0;
                    }
                }
            } else if (gFxAction[5][i] == 1 || gFxActionPrev[5][i] == 1) {
                if (gFxAction[5][i] != 1) {
                    gFxOn[3][i] = 0;
                    gFxActionPrev[5][i] = 0;
                    D_800EC6F8[5][i] = 1;
                    D_800EB870[i] = 1;
                } else {
                    gFxActionPrev[5][i] = 1;
                    if (gFxFrame[i] == 0) {
                        gFxDone[3][i] = 0;
                        D_800EC6F8[5][i] = 0;
                        D_800EB870[i] = 0;
                        gFxOn[3][i] = 1;
                    }
                    if (gFxDone[3][i] == 1) {
                        gFxAction[5][i] = 0;
                        D_800EC6F8[5][i] = 1;
                        D_800EB870[i] = 1;
                        gFxActionPrev[5][i] = 0;
                    }
                }
            }
        }
        /* slot 4 */
        if (gFxAction[4][i] == 1 || gFxActionPrev[4][i] == 1) {
            if (gFxAction[4][i] != 1) {
                gFxOn[14][i] = 0;
                gFxActionPrev[4][i] = 0;
                D_800EC6F8[4][i] = 1;
                D_800EB870[i] = 1;
            } else {
                gFxActionPrev[4][i] = 1;
                if (gFxFrame[i] == 0) {
                    gFxDone[14][i] = 0;
                    D_800EC6F8[4][i] = 0;
                    D_800EB870[i] = 0;
                    gFxOn[14][i] = 1;
                }
                if (gFxDone[14][i] == 1) {
                    gFxAction[4][i] = 0;
                    D_800EC6F8[4][i] = 1;
                    D_800EB870[i] = 1;
                    gFxActionPrev[4][i] = 0;
                }
            }
        }
    }
}
