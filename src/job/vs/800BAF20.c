#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10[12];
} Struct_800EE5B8;

typedef struct {
    s32 unk0;
    s32 unk4[8];
} Struct_800EEDF8;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC[12];
    s32 unk3C;
} Struct_8008D610;

s32 func_80049D70(void);

extern s16 D_80084342;
extern Struct_8008D610 D_8008D610;
extern s32 D_800C7F40[];
extern s32 D_800C7F5C[];
extern u16 D_800C7F7C[][4][3][6];
extern u16 D_800C82DC[][4][3][6][6];
extern s32 D_800C8CFC[];
extern u8 D_800C8D18[];
extern u8 D_800C8D20[];
extern s32 gCommandInput[2][2];
extern s32 gBattleFlags;
extern s16 D_800EE0C0[];
extern Struct_800EE5B8 D_800EE5B8[];
extern Struct_800EEDF8 gFighterStatus[];
extern s16 gAiMood[];

/* US 0x800BAF20 */
void Ai_PickCommands(s32 arg0, s32 arg1, s32 arg2) {
    s32 idx;
    s32 j;
    s32 k;
    s32 v;
    s32 level;
    s16 r;

    if (gCommandInput[arg0][arg1] == -1) {
        if (!(func_80049D70() & 0x1F) || gCommandInput[arg0 ^ 1][1] != -1) {
            r = func_80049D70() & 0x3FF;
            level = (D_8008D610.unk3C >> (arg0 * 16)) & 0xFFFF;
            j = 0;
            if ((s16)level < 0) {
                level = 0;
            }
            if ((s16)level >= 3) {
                level = 2;
            }
            v = (D_800EE5B8[arg0 ^ 1].unk4 == 0) * 2;
            if (D_800EE5B8[arg0].unk4 == 0) {
                v++;
            }
            for (; gCommandInput[arg0][arg1] <= 0; j++) {
                r -= D_800C7F7C[D_800EE0C0[arg0 + 1]][v][level][j];
                if (r < 0) {
                    gCommandInput[arg0][arg1] = D_800C7F40[j];
                    if (j == 0) {
                        D_8008D610.unk3C -= 1 << (arg0 * 16);
                    }
                    if (j == 1) {
                        D_8008D610.unk3C += 1 << (arg0 * 16);
                    }
                }
            }
            if (arg1 != 0) {
                if (gCommandInput[arg0][0] == 1 && gCommandInput[arg0][1] == 2) {
                    gCommandInput[arg0][1] = -1;
                    D_8008D610.unk3C -= 1 << (arg0 * 16);
                }
                if (gCommandInput[arg0][0] == 2 && gCommandInput[arg0][1] == 1) {
                    gCommandInput[arg0][1] = -1;
                    D_8008D610.unk3C += 1 << (arg0 * 16);
                }
                if (gCommandInput[arg0][0] == 2 && gCommandInput[arg0][1] == 3) {
                    gCommandInput[arg0][1] = -1;
                }
                if (gCommandInput[arg0][0] == 3 && gCommandInput[arg0][1] == 1) {
                    gCommandInput[arg0][1] = -1;
                    D_8008D610.unk3C += 1 << (arg0 * 16);
                }
            }
        }
    }
    if (gBattleFlags & D_800C7F5C[arg0 ^ 1]) {
        if (arg2 == 0 && gCommandInput[arg0 ^ 1][1] != -1) {
            Struct_800EEDF8 *hp = gFighterStatus;
            Struct_800EE5B8 *stats = D_800EE5B8;

            level = hp[arg0 ^ 1].unk0 * 100 / stats[arg0 ^ 1].unkC;
            if (D_800C8D20[D_800EE0C0[0]] < level && (func_80049D70() & 0xFF) < D_800C8D18[D_800EE0C0[0]]) {
                arg2 = 1;
                gAiMood[arg0] = 1;
            }
        }
    }
    if (arg2 != 0 && gCommandInput[arg0 ^ 1][1] != -1) {
        D_8008D610.unk3C = D_8008D610.unk8 + (D_8008D610.unk8 << 16);
        idx = (D_800EE5B8[arg0 ^ 1].unk4 == 0) * 2;
        if (D_800EE5B8[arg0].unk4 == 0) {
            idx++;
        }
        level = (D_8008D610.unk3C >> (arg0 * 16)) & 0xFFFF;
        if (D_80084342 == 0 && D_8008D610.unk0 < 900) {
            arg2 = 3;
        }
        for (k = 0; k < 2; k++) {
            level += D_800C8CFC[gCommandInput[arg0 ^ 1][k]];
            if ((s16)level < 0) {
                level = 0;
            }
            if ((s16)level >= 3) {
                level = 2;
            }
            r = func_80049D70() & 0x3FF;
            v = gCommandInput[arg0 ^ 1][k] - 1;
            for (j = 0; r >= 0; j++) {
                r -= D_800C82DC[arg2 - 1][idx][level][v][j];
                if (r < 0) {
                    gCommandInput[arg0][k] = D_800C7F40[j];
                    if (j == 0) {
                        level--;
                        D_8008D610.unk3C -= 1 << (arg0 * 16);
                    }
                    if (j == 1) {
                        level++;
                        D_8008D610.unk3C += 1 << (arg0 * 16);
                    }
                }
            }
        }
    }
}
