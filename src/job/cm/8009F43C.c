#include "cm.h"
#include "random_dragons.h"

#ifdef VERSION_JP
#define F43C_CHAR(i, n) gCardDir[arg0][i].unk0[(n) + 7]
#else
#define F43C_CHAR(i, n) gCardDir[arg0][0].unk0[(n) + 7 + (i) * 40]
#endif

s32 atoi(u8 *s);

/* US 0x8009F43C (JOB/CM.X) */
void Team_MakeFromCard(s32 arg0, s32 arg1) {
    u8 buf[8];
    s32 vals[16];
    s32 sums[3];
    s32 counts[32];
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s32 total;
    s32 mod;
    s32 v;

    /* The dragons are there since the start of the menu (RandomDragons_Roll). */
    RULE_DO(RULE_RANDOM_DRAGONS, if (!RandomDragons_HasOtherGame(arg0, arg1)) { return; });
    for (k = 0; k < 32; k++) {
        counts[k] = 0;
    }
    switch (arg1) {
    case 1:
        if (gCardPort[arg0].unk18 != 0) {
            sums[0] = 0;
            sums[1] = 0;
            sums[2] = 0;
            total = 0;
            for (i = 0; i < gCardPort[arg0].unk18; i++) {
                for (n = j = 0; n < 5; n++) {
                    buf[j] = F43C_CHAR(i, n);
                    if (j != 0 || buf[0] != '0' || n >= 4) {
                        j++;
                    }
                }
                buf[j] = 0;
                v = atoi(buf);
                vals[i] = v;
                sums[0] += vals[i] / 2;
                sums[1] += vals[i] / 3;
                sums[2] += vals[i] / 5;
                total += v;
                for (k = 0; k < 32; k++) {
                    if (gRosterProductIds[k] == vals[i]) {
                        counts[k]++;
                    }
                }
            }
            mod = total % 429 + 3;
            gTeamIds[arg0][0] = sums[0] % mod;
            gTeamIds[arg0][1] = sums[1] % mod;
            gTeamIds[arg0][2] = sums[2] % mod;
            if (gTeamIds[arg0][0] == gTeamIds[arg0][1]) {
                gTeamIds[arg0][1]++;
            }
            if (gTeamIds[arg0][1] >= mod + 1) {
                gTeamIds[arg0][1] = 0;
            }
            if (gTeamIds[arg0][0] == gTeamIds[arg0][2]) {
                gTeamIds[arg0][2]++;
            }
            if (gTeamIds[arg0][2] >= mod + 1) {
                gTeamIds[arg0][2] = 0;
            }
            if (gTeamIds[arg0][1] == gTeamIds[arg0][2]) {
                gTeamIds[arg0][2]++;
            }
            if (gTeamIds[arg0][2] >= mod + 1) {
                gTeamIds[arg0][2] = 0;
            }
            for (k = 0; k < 32; k++) {
                if (counts[k] != 0) {
                    /* REFACTOR(count): i, and not the constant 2. This use of
                     * i after the last use of total makes cse2 keep i in the
                     * entry test of the card loop, so i gets one more
                     * reference. Any constant in i after the loop does it. */
                    i = 2;
                    gTeamIds[arg0][i] = k + 0x1B0;
                    break;
                }
            }
            break;
        }
    case 0:
    case 2:
        gTeamIds[arg0][0] = 0;
        gTeamIds[arg0][1] = 1;
        gTeamIds[arg0][2] = 2;
        break;
    case 3:
    case 4:
    default:
        gTeamIds[arg0][0] = 0;
        gTeamIds[arg0][1] = 1;
        gTeamIds[arg0][2] = 2;
        break;
    }
}
