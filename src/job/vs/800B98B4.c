#include "vs.h"

#ifdef VERSION_JP
/* A dragon record: 0x72 bytes on JP (names of 6 glyphs). The JP save block
   has 0xD80 bytes. */
#define REC_CUT 0x10
#define REC_FIRST 0x310
#define SAVE_SIZE 0xD80
#define SAVE_RECS 23
#else
/* A dragon record: 0x82 bytes. */
#define REC_CUT 0
#define REC_FIRST 0x320
#define SAVE_SIZE 0x1000
#define SAVE_RECS 25
#endif

void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void File_Load(void *arg0, void *arg1);
void Lzss_Decode(void *arg0, void *arg1, u8 *arg2);
void Snd_LoadSeBank(s32 arg0, s32 arg1);
void Snd_Unload(s32 arg0);
void Tex_Load(void *arg0, s32 arg1, s32 arg2);

#define BUF ((u32 *)PS1_ADDR(0x801B1000))

/* US 0x800B98B4 */
void Battle_Load(void) {
    u32 *p;
    u32 *q;
    u32 *base;
    u32 *block;
    s32 n;
    s32 i;

    Fade_Start(0x10001, 0x7F, 0x60000000, 0);
    Snd_Unload(7);
    Snd_LoadSeBank(2, 1);
    n = gSave[0].unk320[gBattleSetup.unk8[0]].battleSpecies;
    if (n >= 10) {
        n -= 10;
    }
    Snd_LoadSeBank(gFighterSoundBanks[n][gSave[0].unk320[gBattleSetup.unk8[0]].battleForm], 2);
    n = gSave[1].unk320[gBattleSetup.unk8[1]].battleSpecies;
    if (n >= 10) {
        n -= 10;
    }
    Snd_LoadSeBank(gFighterSoundBanks[n][gSave[1].unk320[gBattleSetup.unk8[1]].battleForm], 3);

    File_Load((void *)gBattleTexFile, BUF);
    p = BUF;
    n = *p;
    for (i = 0; n > 0; i++) {
        p++;
        Lzss_Decode((u8 *)BUF + *p, PS1_ADDR(0x80160000), 0);
        Tex_Load(PS1_ADDR(0x80160000), 0, i);
        n--;
    }

    File_Load((void *)gEffectTexFile, BUF);
    p = BUF;
    n = *p;
    while (n > 0) {
        p++;
        Lzss_Decode((u8 *)BUF + *p, PS1_ADDR(0x80160000), 0);
        Tex_Load(PS1_ADDR(0x80160000), 0, 0x13);
        n--;
    }

    gArenaId = gBattleSetup.unk6;
    File_Load(gArenaFiles[gArenaId], BUF);
    p = BUF;
    n = *p;
    while (n > 0) {
        p++;
        Lzss_Decode((u8 *)BUF + *p, PS1_ADDR(0x80160000), 0);
        Tex_Load(PS1_ADDR(0x80160000), 0, 0x13);
        n--;
    }

    File_Load((void *)gBattleDragonFiles[gSave[0].unk320[gBattleSetup.unk8[0]].battleSpecies]
                                    [gSave[0].unk320[gBattleSetup.unk8[0]].battleForm], BUF);
    p = BUF;
    n = *p;
    p++;
    Lzss_Decode((u8 *)BUF + *p, PS1_ADDR(0x80110000), 0);
    p++;
    Lzss_Decode((u8 *)BUF + *p, PS1_ADDR(0x8011EFA0), 0);
    p++;
    Lzss_Decode((u8 *)BUF + *p, PS1_ADDR(0x801A2000), 0);
    while (n >= 4) {
        p++;
        Lzss_Decode((u8 *)BUF + *p, PS1_ADDR(0x801B0000), 0);
        Tex_Load(PS1_ADDR(0x801B0000), 0, 0x13);
        n--;
    }

    File_Load((void *)gBattleDragonFiles[gSave[1].unk320[gBattleSetup.unk8[1]].battleSpecies]
                                    [gSave[1].unk320[gBattleSetup.unk8[1]].battleForm], BUF);
    p = BUF;
    n = *p;
    p++;
    Lzss_Decode((u8 *)BUF + *p, PS1_ADDR(0x80158DA0), 0);
    p++;
    Lzss_Decode((u8 *)BUF + *p, PS1_ADDR(0x80167D40), 0);
    p++;
    while (n >= 4) {
        p++;
        Lzss_Decode((u8 *)BUF + *p, PS1_ADDR(0x801B0000), 0);
        Tex_Load(PS1_ADDR(0x801B0000), 1, 0x13);
        n--;
    }

    File_Load((void *)gWeaponFile, BUF);
    for (i = 0; i < 2; i++) {
        p = BUF;
        n = *p; /* the count, not used; JP needs the read */
        p++;
        p += gSave[i].unk320[gBattleSetup.unk8[i]].gear[0].unk0 >> 1;
        q = BUF + (*p >> 2);
        p = q;
        q++;
        Lzss_Decode(p + (*q >> 2), (void *)gWeaponModelData[i + 2], 0);
        q++;
        Lzss_Decode(p + (*q >> 2), (void *)gWeaponModelData[i], 0);
    }

    File_Load((void *)gReflectorFile, BUF);
    for (i = 0; i < 2; i++) {
        p = BUF + 1;
        p += gSave[i].unk320[gBattleSetup.unk8[i]].gear[1].unk0 >> 1;
        block = BUF + (*p >> 2);
        n = *block;
        q = block + 1;
        base = block;
        Lzss_Decode(base + (*q >> 2), (void *)gReflectorModelData[i], 0);
        while (n >= 2) {
            q++;
            Lzss_Decode(base + (*q >> 2), PS1_ADDR(0x801B0000), 0);
            Tex_Load(PS1_ADDR(0x801B0000), i, 0x13);
            n--;
        }
    }

    File_Load((void *)gEffectModelFile, PS1_ADDR(0x801B0000));
    gBattlePhase = 0x80000001;
    gBattleFlags &= ~0x10000;
}
