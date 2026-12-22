#ifndef SM_H
#define SM_H

#include "common.h"
#include "exe.h"

/* The 0x24-byte record of many arrays in the overlay. The game sorts most of
   them as sprites, so it is the sprite type of the library. */
typedef GsSPRITE Unk24;

/* The record at gMiniGame (US). */
typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
} UnkAE40;

/* Pad masks that JP tests in place of the US mask (JP round 2, measured
 * against the JP JOB/SM.X). The names are guesses: the US game confirms
 * with cross (0x40) and the JP game with circle (0x20). */
#ifdef VERSION_JP
#define SM_PAD_OK 0x20
#define SM_PAD_BACK 0x40
#define SM_PAD_CLOSE 0x60
#else
#define SM_PAD_OK 0x40
#define SM_PAD_BACK 0x10
#define SM_PAD_CLOSE 0x80
#endif

#endif
