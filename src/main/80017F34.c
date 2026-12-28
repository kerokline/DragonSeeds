#include "common.h"
#include "exe.h"
#include "smooth.h"

/* One source file of the game: the memory card, the sound, the pictures and
 * the models. The functions are in the order of the source file, which is the
 * order on JP. On US, -O3 puts the small functions at the end, in the order of
 * their first declaration: that is the order of the prototypes below
 * (docs/exe-files.md). Do not change either order. */

typedef struct {
    u8 unk0[0x18];
    s32 size;
    u8 unk1C[0xC];
} Entry28;

typedef struct {
    u8 minute, second, sector, track;
} CdlLOC;

typedef struct {
    CdlLOC pos;
    u32 size;
    char name[16];
} CdlFILE;

typedef struct {
    u8 unk0[0xC];
} Unk0C;

s32 Card_Probe(s32 port);
void Card_Init(void);
s32 Card_Update(CardRequest name);
void Snd_Init(void);
void Snd_LoadBgm(s32 idx);
void Snd_LoadSeBank(s32 id, s32 ch);
void Snd_Unload(s32 mask);
s32 Snd_PlayXa(s32 arg);
s32 Snd_UpdateXa(void);
void Snd_ResumeXa(void);
void Portrait_Load(s32 idx);
void Portrait_Draw(s32 x, s32 y, s32 flags, s32 dy);
void Menu_MoveListCursor(s32 win, s32 pad, s32 total, s32 *cursor, s32 *top);
void Dlg_InitWindow(s32 x, s32 y, s32 w, s32 h);
void Debug_SaveScreenshot(void);
void Model_UnpackGear(s32 idx, s32 a, s32 b);
void Model_LinkObjects(s32 pl, s32 hide0, s32 hide2);
void Model_Draw(s32 i, s32 hold);
void Model_InitCoords(void);
void Tex_Load(u32 *tim, s32 page, s32 idx);
s32 Menu_DrawChoiceBox(s32 sel, s32 set, s32 n);
s32 Card_Sync(void);
s32 Card_CountBlocks(s32 count, Entry28 *p);
void Card_ResetProbe(void);
void Snd_Shutdown(void);
void Snd_PlaySe(s32 arg0);
void Snd_StopSe(s32 arg0);
void Snd_StopAllVoices(void);
void Snd_PlayBgm(s16 arg0);
void Snd_PauseBgm(s16 arg0);
void Snd_FadeBgm(s32 mode, s16 id, s32 unused, s32 arg3);
void Snd_ResumeBgm(s16 arg0);
void Snd_StopXa(void);
void Snd_ApplyBgmVolume(void);
void Snd_ApplyOutputMode(void);
void Gfx_SetClipAreas(Unk0C *arg0, s16 x0, s16 y0, s16 x1, s16 y1);
void Tim_Load(u32 *tim);
void Tim_LoadAt(u32 *tim, s32 x, s32 y, s32 cx, s32 cy);
void Menu_ResetChoiceBox(s32 arg0);
void Tim_LoadBackground(s32 i);
void Tim_LoadEntryAt(s32 i, s32 x, s32 y, s32 cx, s32 cy);
void Sprite_Set(s32 i, s32 tp, s32 tx, s32 ty, s32 attribute, s32 x, s32 y,
                   s32 w, s32 h, s32 u, s32 v, s32 cx, s32 cy);
void Box_Set(s32 arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, u8 arg6, u8 arg7, u8 arg8);
void Mem_Clear(u8 *buf, s32 size);
void Model_SetAnim(s32 i, s32 j);
void Model_LoadGearFiles(void);
void Model_LoadDragon(s32 arg0, s32 arg1, s32 arg2);
void Model_MoveTexRows(s32 *p);
void Coord_SetRotation(void *r, GsCOORDINATE2 *c);
/* The first declarations of these two came after those of the others. */
void Snd_XaPositionCallback(u8 arg0, sptr arg1);
void Num_SplitDigits(s32 *value, s32 *out);

s32 Cd_FindFile(CdlFILE *file, char *name);
void File_Load(u8 *name, u8 *dst);
void Lzss_Decode(void *data, void *dest, u8 *stop);
void Model_PoseAndDraw(s32 arg0, s32 arg1, void *arg2, void *arg3, s32 arg4);

s32 DrawSync(s32 mode);
s32 DsCommand(s32 com, u8 *param, void (*cb)(u8, sptr), s32 count);
s32 DsControl(s32 com, u8 *param, u8 *result);
void DsFlush(void);
CdlLOC *DsIntToPos(s32 i, CdlLOC *p);
void DsMix(CdlATV *vol);
s32 DsPacket(s32 mode, CdlLOC *loc, s32 com, void (*cb)(u8, sptr), s32 count);
s32 DsPosToInt(CdlLOC *loc);
u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
void GsGetTimInfo(u32 *tim, GsIMAGE *im);
void GsInitCoordinate2(GsCOORDINATE2 *super, GsCOORDINATE2 *base);
void GsLinkObject4(u32 *tmd, GsDOBJ2 *obj, s32 n);
void GsMapModelingData(u32 *p);
void GsSortBoxFill(GsBOXF *box, GsOT *ot, s32 pri);
void GsSortSprite(GsSPRITE *sp, GsOT *ot, s32 pri);
void LoadImage(RECT *rect, u32 *p);
void MemCardAccept(s32 chan);
s32 MemCardCreateFile(s32 chan, char *name, s32 blocks);
s32 MemCardDeleteFile(s32 chan, char *name);
void MemCardExist(s32 chan);
s32 MemCardFormat(s32 chan);
void MemCardGetDirentry(s32 chan, char *pat, CardDirEntry *dir, s32 *count, s32 start, s32 max);
void MemCardReadFile(s32 chan, char *name, u8 *data, s32 offset, s32 size);
s32 MemCardSync(s32 mode, s32 *cmd, s32 *result);
void MemCardWriteFile(s32 chan, char *name, u8 *data, s32 offset, s32 size);
void RotMatrixZYX(void *r, MATRIX *m);
void SetDrawArea(Unk0C *arg0, RECT *rect);
void SetPolyG4(POLY_G4 *p);
void SetSemiTrans(void *p, s32 abe);
void SetShadeTex(void *p, s32 tge);
void SsEnd(void);
void SsInit(void);
void SsQuit(void);
void SsSeqClose(s16 seq);
s16 SsSeqOpen(u8 *seq, s16 vab);
void SsSeqPause(s16 seq);
void SsSeqPlay(s16 seq, s32 arg1, s32 arg2);
void SsSeqReplay(s16 seq);
void SsSeqSetCrescendo(s16 seq, s16 vol, s32 time);
void SsSeqSetDecrescendo(s16 seq, s16 vol, s32 time);
void SsSeqSetVol(s16 seq, s16 l, s16 r);
void SsSetMono(void);
void SsSetStereo(void);
void SsSetTableSize(void *p, s32 a, s32 b);
void SsSetTickMode(s32 a);
void SsStart2(void);
void SsUtAllKeyOff(s32 mode);
void SsVabClose(s16 vab);
s16 SsVabOpenHead(u8 *head, s16 id);
s16 SsVabTransBody(u8 *body, s16 vab);
void SsVabTransCompleted(s32 arg);
void SsVoKeyOff(s32 arg0, s32 arg1);
void SsVoKeyOn(s32 arg0, s32 arg1, u16 l, u16 r);
void StoreImage(RECT *rect, u32 *p);
s32 close(s32 fd);
s32 open(u8 *name, s32 mode);
s32 printf(char *fmt, ...);
s32 sprintf(u8 *buf, u8 *fmt, ...);
void strcpy(void *arg0, s32 arg1);
s32 write(s32 fd, void *buf, s32 n);

/* US 0x8001A6A8 */
void Card_ResetProbe(void) {
    gCardProbeStep = 0;
}

/* US 0x80017F34: a step of a three-state sequence for one port. The early
 * exits are breaks, so they return ret through the shared return. */
s32 Card_Probe(s32 port) {
    s32 ret = 0;

    switch (gCardProbeStep) {
    case 0:
        if (Card_Sync() != -1) {
            break;
        }
        gCardPort[port].unk20[0] = 0;
        gCardRequest.unk0 = port;
        gCardProbeStep++;
        break;
    case 1:
        Card_Update(gCardRequest);
        if (gCardPort[port].unk20[0] == 0) {
            break;
        }
        gCardProbeStep++;
        break;
    case 2:
        Card_Update(gCardRequest);
        if (gCardPort[port].unk0 == 3) {
            break;
        }
        if (gCardPort[port].unk20[2] != 0) {
            break;
        }
        if (gCardPort[port].unk0 == 1 && gCardPort[port].unk18 == 0) {
            ret = 4;
            break;
        }
        if (gCardPort[port].unk0 == 2) {
            ret = 2;
        } else if (gCardPort[port].unk4 == 4) {
            ret = 3;
        } else {
            ret = 1;
        }
        break;
    }
    return ret;
}

/* US 0x80018170 */
void Card_Init(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        gCardPort[i].unk0 = 2;
        gCardPort[i].unk4 = 1;
        gCardPort[i].unk18 = 0;
        gCardPort[i].unk10 = 0;
        for (j = 0; j < 10; j++) {
            gCardPort[i].unk20[j] = 0;
        }
        gCardPort[i].unk1C = 0;
    }
    gCardRequest.unk0 = 0;
    strcpy(gCardRequest.unk4, 0);
    gCardRequest.unk20 = gSave[0].magic;
    gCardRequest.unk24 = 0;
    gCardRequest.unk28 = 0;
}

/* US 0x8001A624 */
s32 Card_Sync(void) {
    return MemCardSync(1, &gCardCommand, &gCardResult);
}

/* US 0x80018218 */
s32 Card_Update(CardRequest name) {
    s32 slot;
    s32 ret;
    s32 chan;
    s32 r;

    slot = name.unk0;
    ret = 0;
    chan = slot << 4;
    switch (MemCardSync(1, &gCardCommand, &gCardResult)) {
    case 0:
        break;
    case -1:
        switch (gCardPort[slot].unk1C) {
        case 1:
        case 2:
        case 4:
        case 5:
        case 8:
            gCardPort[slot].unk20[2] = 1;
        case 3:
        case 6:
        case 7:
            MemCardExist(chan);
            gCardPort[slot].unk1C <<= 4;
            break;
        case 0x10:
            r = MemCardCreateFile(chan, name.unk4, 1);
            gCardPort[slot].unk20[1] = r;
            if (r != 0) {
                gCardPort[slot].unk1C = 0;
                break;
            }
            gCardPort[slot].unk1C = 0x20;
        case 0x20:
            MemCardWriteFile(chan, name.unk4, name.unk20, name.unk24, name.unk28);
            gCardPort[slot].unk1C = 0x21;
            break;
        case 0x21:
            if (gCardPort[slot].unkC != 0) {
                gCardPort[slot].unk1C = 0;
            } else {
                MemCardAccept(chan);
                gCardPort[slot].unk1C = 0;
            }
            break;
        case 0x30:
            MemCardReadFile(chan, name.unk4, name.unk20, name.unk24, name.unk28);
            gCardPort[slot].unk1C = 0x31;
            break;
        case 0x31:
            gCardPort[slot].unk1C = 0;
            break;
        case 0x40:
            if ((gCardPort[slot].unk10 = MemCardFormat(chan)) == 0) {
                gCardPort[slot].unk20[2] = 1;
                gCardPort[slot].unk1C = 0x41;
            } else {
                gCardPort[slot].unk1C = 0;
            }
            break;
        case 0x41:
            MemCardAccept(chan);
            gCardPort[slot].unk1C = 0;
            break;
        case 0x50:
            MemCardAccept(chan);
            gCardPort[slot].unk1C = 0;
            break;
        case 0x70:
            r = MemCardDeleteFile(chan, name.unk4);
            gCardPort[slot].unk20[1] = r;
            if (r == 0) {
                gCardPort[slot].unk20[2] = 1;
                gCardPort[slot].unk1C = 0x71;
            } else {
                /* REFACTOR(weight): a second store of the same value. It keeps
                   this block out of the cross-jump of jump2, and reorg
                   deletes it. The source statement is not known. */
                gCardPort[slot].unk20[1] = r;
                gCardPort[slot].unk1C = 0;
            }
            break;
        case 0x71:
            MemCardAccept(chan);
            gCardPort[slot].unk1C = 0;
            break;
        case 0x80:
            gCardPort[slot].unk20[2] = 1;
            gCardPort[slot].unk1C = 0x81;
            break;
        case 0x81:
            MemCardAccept(chan);
            gCardPort[slot].unk1C = 0;
            break;
        case 0:
        default:
            MemCardExist(chan);
            gCardPort[slot].unk1C = 0;
            break;
        }
        break;
    case 1:
        ret = 1;
        switch (gCardCommand) {
        case 1:
            gCardPort[slot].unk0 = gCardResult;
            switch (gCardResult) {
            case 0:
                gCardPort[slot].unk20[0] = 1;
                gCardPort[slot].unk20[2] = 0;
                break;
            case 3:
                gCardPort[slot].unk20[3] = 1;
                MemCardAccept(chan);
                return ret;
            default:
                gCardPort[slot].unk18 = 0;
                gCardPort[slot].unk20[2] = 0;
                gCardPort[slot].unk20[0] = 1;
                break;
            }
            break;
        case 2:
            gCardPort[slot].unk20[0] = 1;
            gCardPort[slot].unk4 = gCardResult;
            if (gCardResult == 0 || gCardResult == 3) {
                gCardPort[slot].unk18 = 0;
                MemCardGetDirentry(chan, "*", &gCardDir[slot][0], &gCardPort[slot].unk18, 0, 15);
                gCardPort[slot].unk20[2] = 0;
                printf("CARD DATA RESET\n");
            } else {
                printf("OUT\n");
                gCardPort[slot].unk20[2] = 0;
            }
            break;
        case 3:
        case 5:
            gCardPort[slot].unk8 = gCardResult;
            break;
        case 4:
        case 6:
            gCardPort[slot].unkC = gCardResult;
            break;
        }
        break;
    }
    return ret;
}

/* US 0x8001A654: the number of 0x2000-byte blocks that count entries use. */
s32 Card_CountBlocks(s32 count, Entry28 *p) {
    s32 i;
    s32 n;

    n = 0;
    for (i = 0; i < count; i++) {
        n += p[i].size / 0x2000 + ((p[i].size & 0x1FFF) != 0);
    }
    return n;
}

/* US 0x8001872C */
void Snd_Init(void) {
    s32 i;
    u8 *p;
    u8 *q;

    SsInit();
    SsSetTableSize(gSeqTable, 1, 1);
    SsSetTickMode(1);
    SsStart2();
    gSoundOptions.unk0[0] = 0;
    gSoundOptions.unk0[1] = 0x7F;
    gSoundOptions.unk0[2] = 0x7F;
    gSoundOptions.unk0[3] = 0;
    i = 3;
    p = gVabOpen + i;
    while (i >= 0) {
        *p = 0;
        i--;
        p--;
    }
    i = 3;
    q = gSeqOpen + i;
    while (i >= 0) {
        *q = 0;
        i--;
        q--;
    }
    for (i = 0; i < 4; i++) {
        gSndLoaded[i].a = -1;
        gSndLoaded[i].b = -1;
    }
}

/* US 0x8001A6DC */
void Snd_PlaySe(s32 arg0) {
    u16 vol;

    vol = gSoundOptions.unk0[2] * 36 / 127;
    SsVoKeyOff(gSeTones[arg0].a, gSeTones[arg0].b);
    SsVoKeyOn(gSeTones[arg0].a, gSeTones[arg0].b, vol, vol);
}

/* US 0x8001A760 */
void Snd_StopSe(s32 arg0) {
    SsVoKeyOff(gSeTones[arg0].a, gSeTones[arg0].b);
}

/* US 0x8001A798 */
void Snd_StopAllVoices(void) {
    SsUtAllKeyOff(0);
}

/* US 0x8001A7B8 */
void Snd_PlayBgm(s16 arg0) {
    SsSeqPlay(arg0, 1, 0);
#ifndef VERSION_JP
    gSndActive |= 2;
#endif
}

/* US 0x8001A7F0 */
void Snd_PauseBgm(s16 arg0) {
#ifndef VERSION_JP
    SsSeqSetVol(gSeqIds[3], 0, 0);
#endif
    SsSeqPause(arg0);
#ifndef VERSION_JP
    gSndActive &= 1;
#endif
}

/* US 0x8001A8E4 */
void Snd_ResumeBgm(s16 arg0) {
    u8 t = gSoundOptions.unk0[1];

    SsSeqSetVol(gSeqIds[3], t, t);
    SsSeqReplay(arg0);
#ifndef VERSION_JP
    gSndActive |= 2;
#endif
}

/* US 0x8001A840 */
void Snd_FadeBgm(s32 mode, s16 id, s32 unused, s32 arg3) {
    s32 v = gSoundOptions.unk0[1];

    if (mode == 1) {
        SsSeqSetDecrescendo(id, v, arg3);
#ifndef VERSION_JP
        gSndActive &= 1; /* JP does not keep these flags. */
#endif
    }
    if (mode == 0) {
        SsSeqSetCrescendo(id, v, arg3);
#ifndef VERSION_JP
        gSndActive |= 2; /* JP does not keep these flags. */
#endif
    }
}

/* US 0x8001A9A0 */
void Snd_ApplyBgmVolume(void) {
    /* With a u8, the function is too large for GCC to inline, and US does not
     * put it at the end of the file. */
    s32 v = gSoundOptions.unk0[1];

    SsSeqSetVol(gSeqIds[3], v, v);
    gXaVolume.val1 = 0;
    gXaVolume.val3 = 0;
    gXaVolume.val0 = gSoundOptions.unk0[1] * 90 / 127;
    gXaVolume.val2 = gSoundOptions.unk0[1] * 90 / 127;
    DsMix(&gXaVolume);
}

/* US 0x8001AA58 */
void Snd_ApplyOutputMode(void) {
    if (gSoundOptions.unk0[3] == 0) {
        SsSetStereo();
    } else {
        SsSetMono();
    }
}

/* US 0x8001A6B4 */
void Snd_Shutdown(void) {
    SsEnd();
    SsQuit();
}

/* US 0x800187F4 */
void Snd_LoadBgm(s32 idx) {
    s32 n = idx;
    u8 *base;
    s32 off;

    if (gVabOpen[3] == 1 && gSndLoaded[3].a == 1 && gSndLoaded[3].b == idx) {
        printf(gBgmLoadedDebugText);
        return;
    }
    printf(gBgmLoadDebugText);
    if (gVabOpen[3] == 1) {
        Snd_Unload(4);
    }
    base = PS1_ADDR(0x80160000);
    File_Load(gBgmFiles[n], base);
    /* REFACTOR(count): one variable for the three header words. It is
     * set three times, so it is not local, and it does not get the a0
     * hint of the sum (retail word in v0) */
    off = D_80160004;
    Lzss_Decode((u8 *)PS1_ADDR(0x80160000) + off, PS1_ADDR(0x801F8000), 0);
    base = PS1_ADDR(0x80160000);
    off = D_80160008;
    Lzss_Decode(base + off, PS1_ADDR(0x80120000), 0);
    base = PS1_ADDR(0x80160000);
    off = D_8016000C;
    Lzss_Decode(base + off, PS1_ADDR(0x801FC000), 0);
    gVabIds[3] = SsVabOpenHead(PS1_ADDR(0x801F8000), 3);
    if (gVabIds[3] < 0) {
        gSndLoadError = 1;
        printf(gBgmHeadErrorDebugFormat, gVabIds[3]);
        return;
    }
    if (SsVabTransBody(PS1_ADDR(0x80120000), gVabIds[3]) != gVabIds[3]) {
        gSndLoadError = 2;
        printf(gBgmBodyErrorDebugText);
        return;
    }
    SsVabTransCompleted(1);
    gSeqIds[3] = SsSeqOpen(PS1_ADDR(0x801FC000), gVabIds[3]);
    SsSeqSetVol(gSeqIds[3], gSoundOptions.unk0[1], gSoundOptions.unk0[1]);
    gVabOpen[3] = 1;
    gSeqOpen[3] = 1;
    gSndLoaded[3].a = 1;
    gSndLoaded[3].b = idx;
#ifndef VERSION_JP
    /* JP does not have this statement (logic) */
    gSndActive &= 1;
#endif
}

/* US 0x800189FC */
void Snd_LoadSeBank(s32 id, s32 ch) {
    s16 r;

    if (gVabOpen[ch] == 1) {
        if (gSndLoaded[ch].a == 0 && gSndLoaded[ch].b == id) {
            return;
        }
        Snd_Unload(1 << (ch - 1));
    }
    File_Load(gSeBankFiles[id][0], gSeBankHeads[ch]);
    File_Load(gSeBankFiles[id][1], gSeBankBodies[ch]);
    r = gVabIds[ch] = SsVabOpenHead(gSeBankHeads[ch], gSeBankVabIds[ch]);
    if (r < 0) {
        gSndLoadError = 1;
        printf(gSeHeadErrorDebugText, r);
        return;
    }
    if (SsVabTransBody(gSeBankBodies[ch], r) != gVabIds[ch]) {
        gSndLoadError = 2;
        printf(gSeBodyErrorDebugText);
        return;
    }
    SsVabTransCompleted(1);
    gVabOpen[ch] = 1;
    gSeqOpen[ch] = 0;
    gSndLoaded[ch].a = 0;
    gSndLoaded[ch].b = id;
}

/* US 0x80018BBC */
void Snd_Unload(s32 mask) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if ((mask >> i) & 1) {
            if (gSeqOpen[i + 1] != 0) {
                gSeqOpen[i + 1] = 0;
                SsSeqClose(gSeqIds[i + 1]);
            }
            if (gVabOpen[i + 1] != 0) {
                gVabOpen[i + 1] = 0;
                SsVabClose(gVabIds[i + 1]);
            }
            gSndLoaded[i + 1].a = -1;
            gSndLoaded[i + 1].b = -1;
        }
    }
}

/* US 0x80018CC4 */
s32 Snd_PlayXa(s32 arg) {
    CdlFILE file;
    u8 param[2];
    s32 ret = 0;
    s32 track;
    s32 pos;

    gXaChannel = (arg >> 16) & 0xF;
    gXaLoop = (arg >> 20) & 1;
    gXaDone = 0;
    track = arg & 0xFFFF;
    gXaCdMode[0] = 0xC8;
    DsCommand(0xE, gXaCdMode, 0, -1);
    if (Cd_FindFile(&file, gXaFiles[track]) == 0) {
        ret = 1;
    } else {
        param[0] = 1;
        param[1] = gXaChannel;
        DsControl(0xD, param, 0);
        pos = DsPosToInt(&file.pos);
        gXaStart = pos;
        gXaEnd = pos + gXaLengths[track][gXaChannel];
        gXaPosition = pos;
        gXaVolume.val1 = 0;
        gXaVolume.val3 = 0;
        gXaVolume.val0 = gSoundOptions.unk0[1] * 90 / 127;
        gXaVolume.val2 = gSoundOptions.unk0[1] * 90 / 127;
        DsMix(&gXaVolume);
        DsPacket(0xC8, &file.pos, 0x1B, 0, -1);
#ifndef VERSION_JP
        gSndActive |= 1;
#endif
    }
    return ret;
}

/* US 0x80018E8C */
s32 Snd_UpdateXa(void) {
    CdlLOC loc;

    if (gXaDone == 0 && (gFrameCount & 0x1F) == 0) {
        if (gXaPosition > gXaEnd || gXaPosition < gXaStart - 300) {
            if (gXaLoop != 0) {
                gXaVolume.val0 = 0;
                gXaVolume.val1 = 0;
                gXaVolume.val2 = 0;
                gXaVolume.val3 = 0;
                DsMix(&gXaVolume);
                gXaPosition = gXaStart;
                DsIntToPos(gXaStart, &loc);
                gXaVolume.val0 = gSoundOptions.unk0[1] * 90 / 127;
                gXaVolume.val1 = 0;
                gXaVolume.val2 = gSoundOptions.unk0[1] * 90 / 127;
                gXaVolume.val3 = 0;
                DsMix(&gXaVolume);
                DsPacket(200, &loc, 0x1B, 0, -1);
            } else {
                Snd_StopXa();
                gXaDone = 1;
#ifndef VERSION_JP
                gSndActive &= 2; /* JP does not clear these flags. */
#endif
            }
        } else if (DsCommand(0x11, 0, Snd_XaPositionCallback, 0) == 0) {
            Snd_StopXa();
            gXaDone = 1;
        }
    }
    return gXaDone;
}

/* US 0x8001B2E8 */
void Snd_XaPositionCallback(u8 arg0, sptr arg1) {
    s32 v;

    if (arg0 == 2) {
        v = DsPosToInt((CdlLOC *)(arg1 + 5));
        if (v > 0) {
            gXaPosition = v;
        }
    }
}

/* US 0x8001A938 */
void Snd_StopXa(void) {
    gXaVolume.val0 = 0;
    gXaVolume.val1 = 0;
    gXaVolume.val2 = 0;
    gXaVolume.val3 = 0;
    DsMix(&gXaVolume);
    gXaCdMode[0] = 0xC8;
    DsCommand(9, gXaCdMode, 0, -1);
    DsFlush();
#ifndef VERSION_JP
    gSndActive &= 2;
#endif
}

/* US 0x80019060 */
void Snd_ResumeXa(void) {
    gXaVolume.val1 = 0;
    gXaVolume.val3 = 0;
    gXaVolume.val0 = gSoundOptions.unk0[1] * 90 / 127;
    gXaVolume.val2 = gSoundOptions.unk0[1] * 90 / 127;
    DsMix(&gXaVolume);
    gXaCdMode[0] = 0xC8;
    DsCommand(0x1B, gXaCdMode, 0, -1);
#ifndef VERSION_JP
    gSndActive |= 1; /* JP does not set this flag. */
#endif
}

/* US 0x8001AA94 */
void Gfx_SetClipAreas(Unk0C *arg0, s16 x0, s16 y0, s16 x1, s16 y1) {
    RECT rect;
    u16 i;
    s16 w;
    s16 h;

    w = x1 - x0;
    h = y1 - y0;
    for (i = 0; i < 2; i++) {
        rect.x = PSDBASEX[1 - i] + x0;
        rect.y = PSDBASEY[1 - i] + y0;
        rect.w = w;
        rect.h = h;
        SetDrawArea(&arg0[i], &rect);
    }
}

/* US 0x8001AB78 */
void Tim_Load(u32 *tim) {
    RECT rect;
    GsIMAGE image;

    GsGetTimInfo(tim + 1, &image);
    rect.x = image.px;
    rect.y = image.py;
    rect.w = image.pw;
    rect.h = image.ph;
    LoadImage(&rect, image.pixel);
    if ((image.pmode >> 3) & 1) {
        rect.x = image.cx;
        rect.y = image.cy;
        rect.w = image.cw;
        rect.h = image.ch;
        LoadImage(&rect, image.clut);
    }
}

/* US 0x8001AC08 */
void Tim_LoadAt(u32 *tim, s32 x, s32 y, s32 cx, s32 cy) {
    RECT rect;
    GsIMAGE image;

    GsGetTimInfo(tim + 1, &image);
    rect.x = x;
    rect.y = y;
    rect.w = image.pw;
    rect.h = image.ph;
    LoadImage(&rect, image.pixel);
    if ((image.pmode >> 3) & 1) {
        rect.x = cx;
        rect.y = cy;
        rect.w = image.cw;
        rect.h = image.ch;
        LoadImage(&rect, image.clut);
    }
}

/* US 0x80019130: Tim_LoadAt is inlined. Each load sets the archive pointer
 * again. That gives retail its two registers for the base and the entry. */
void Portrait_Load(s32 idx) {
    s32 *arc;

    arc = PS1_ADDR(0x80160000);
    Lzss_Decode((u8 *)PS1_ADDR(0x80160000) + arc[idx + 1], PS1_ADDR(0x80120000), 0);
    Tim_LoadAt(PS1_ADDR(0x80120000), 0x1C0, 0x100, 0x2C0, 0x1F2);
    DrawSync(0);
    arc = PS1_ADDR(0x80160000);
    Lzss_Decode((u8 *)PS1_ADDR(0x80160000) + arc[idx + 4], PS1_ADDR(0x80120000), 0);
    Tim_LoadAt(PS1_ADDR(0x80120000), 0x240, 0x100, 0x2C0, 0x1F2);
    DrawSync(0);
    arc = PS1_ADDR(0x80160000);
    Lzss_Decode((u8 *)PS1_ADDR(0x80160000) + arc[idx + 2], PS1_ADDR(0x80120000), 0);
    Tim_LoadAt(PS1_ADDR(0x80120000), 0x240, 0x120, 0x2C0, 0x1F2);
    DrawSync(0);
    arc = PS1_ADDR(0x80160000);
    Lzss_Decode((u8 *)PS1_ADDR(0x80160000) + arc[idx + 3], PS1_ADDR(0x80120000), 0);
    Tim_LoadAt(PS1_ADDR(0x80120000), 0x240, 0x148, 0x2C0, 0x1F2);
    DrawSync(0);
}

/* US 0x8001ACC4 */
void Tim_LoadBackground(s32 i) {
    RECT rect;
    GsIMAGE image;
    u8 *base = PS1_ADDR(0x80160000);

    Lzss_Decode(base + ((s32 *)(base + 4))[i], PS1_ADDR(0x80120000), 0);
    GsGetTimInfo(PS1_ADDR(0x80120004), &image);
    rect.x = 0x1C0;
    rect.y = 0;
    rect.w = image.pw;
    rect.h = image.ph;
    LoadImage(&rect, image.pixel);
    if ((image.pmode >> 3) & 1) {
        rect.x = 0x2C0;
        rect.y = 0x1F0;
        rect.w = image.cw;
        rect.h = image.ch;
        LoadImage(&rect, image.clut);
    }
    DrawSync(0);
}

/* US 0x8001AD7C */
void Tim_LoadEntryAt(s32 i, s32 x, s32 y, s32 cx, s32 cy) {
    RECT rect;
    GsIMAGE image;
    u8 *base = PS1_ADDR(0x80160000);

    Lzss_Decode(base + ((s32 *)(base + 4))[i], PS1_ADDR(0x80120000), 0);
    GsGetTimInfo(PS1_ADDR(0x80120004), &image);
    rect.x = x;
    rect.y = y;
    rect.w = image.pw;
    rect.h = image.ph;
    LoadImage(&rect, image.pixel);
    if ((image.pmode >> 3) & 1) {
        rect.x = cx;
        rect.y = cy;
        rect.w = image.cw;
        rect.h = image.ch;
        LoadImage(&rect, image.clut);
    }
    DrawSync(0);
}

/* US 0x800193DC */
void Portrait_Draw(s32 x, s32 y, s32 flags, s32 dy) {
    s32 t;

    WIDE_ANCHOR(WIDE_RIGHT);
    SMOOTH_PLACE(2030, 0, 0);
    SMOOTH_GROUP(x, y);
    t = (flags >> 4) & 1;
    if (t) {
        gSprites[6].x = x;
        gSprites[6].y = y + dy;
        gSprites[6].v = 0;
        SMOOTH_SPRITE(&gSprites[6], 0, 0);
        GsSortSprite(&gSprites[6], &gOt0[gActiveBuffer], 2);
    }
    t = flags & 0xF;
    switch (t) {
    case 1:
        gSprites[6].x = x;
        gSprites[6].y = y + dy + 0x20;
        gSprites[6].v = 0x20;
        SMOOTH_SPRITE(&gSprites[6], 1, 0);
        GsSortSprite(&gSprites[6], &gOt0[gActiveBuffer], 2);
        break;
    case 2:
        gSprites[6].x = x;
        gSprites[6].y = y + dy + 0x20;
        gSprites[6].v = 0x48;
        SMOOTH_SPRITE(&gSprites[6], 1, 0);
        GsSortSprite(&gSprites[6], &gOt0[gActiveBuffer], 2);
        break;
    }
    gSprites[7].x = x;
    gSprites[7].y = y;
    SMOOTH_SPRITE(&gSprites[7], 2, 0);
    GsSortSprite(&gSprites[7], &gOt0[gActiveBuffer], 2);
    WIDE_ANCHOR(WIDE_CENTER);
}

/* US 0x8001B324: split a number into eight decimal digits. */
void Num_SplitDigits(s32 *value, s32 *out) {
    s32 d[8];
    s32 i;
    s32 j;
    s32 div;

    for (i = 6; i >= 0; i--) {
        d[i] = 0;
    }
    d[7] = *value;
    if (d[7] > 99999999) {
        d[7] = 99999999;
    }
    div = 10000000;
    for (j = 0; j < 7; j++) {
        for (i = 0; i < 10; i++) {
            if (d[7] < div) {
                break;
            }
            d[7] -= div;
            d[j]++;
        }
        div /= 10;
    }
    for (i = 0; i < 8; i++) {
        out[i] = d[i];
    }
}

/* US 0x80019540: Snd_PlaySe is inlined. */
void Menu_MoveListCursor(s32 win, s32 pad, s32 total, s32 *cursor, s32 *top) {
    s32 v[2];
    s32 rest;

    v[0] = *cursor;
    v[1] = *top;
    if (pad & 0x1000) {
        if (v[0] > 0) {
            Snd_PlaySe(0);
            v[0]--;
        } else if (v[1] > 0) {
            Snd_PlaySe(0);
            v[1]--;
        }
    } else if (pad & 0x4000) {
        rest = total - v[1];
        if (win >= rest) {
            if (v[0] < rest - 1) {
                Snd_PlaySe(0);
                v[0]++;
            }
        } else if (v[0] < win - 1) {
            Snd_PlaySe(0);
            v[0]++;
        } else {
            Snd_PlaySe(0);
            v[1]++;
        }
    }
    *cursor = v[0];
    *top = v[1];
}

/* US 0x8001AE4C */
void Sprite_Set(s32 i, s32 tp, s32 tx, s32 ty, s32 attribute, s32 x, s32 y,
                   s32 w, s32 h, s32 u, s32 v, s32 cx, s32 cy) {
    u16 tpage = GetTPage(tp, 0, tx, ty);

    gSprites[i].attribute = attribute;
    gSprites[i].x = x - 0xA0;
    gSprites[i].y = y - 0x78;
    gSprites[i].w = w;
    gSprites[i].h = h;
    gSprites[i].tpage = tpage;
    gSprites[i].u = u;
    gSprites[i].v = v;
    gSprites[i].cx = cx;
    gSprites[i].cy = cy;
    gSprites[i].r = 0x80;
    gSprites[i].g = 0x80;
    gSprites[i].b = 0x80;
    gSprites[i].mx = 0;
    gSprites[i].my = 0;
    gSprites[i].scalex = 0x1000;
    gSprites[i].scaley = 0x1000;
    gSprites[i].rotate = 0;
}

/* US 0x8001AF50 */
void Box_Set(s32 arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, u8 arg6, u8 arg7, u8 arg8) {
    gBoxes[arg0].attribute = arg1;
    gBoxes[arg0].x = arg2;
    gBoxes[arg0].y = arg3;
    gBoxes[arg0].w = arg4;
    gBoxes[arg0].h = arg5;
    gBoxes[arg0].r = arg6;
    gBoxes[arg0].g = arg7;
    gBoxes[arg0].b = arg8;
}

/* US 0x800197AC */
void Dlg_InitWindow(s32 x, s32 y, s32 w, s32 h) {
    SetPolyG4(&gDlgWindow);
    SetSemiTrans(&gDlgWindow, 1);
    SetShadeTex(&gDlgWindow, 1);
    gDlgWindow.x0 = x - 160;
    gDlgWindow.y0 = y - 120;
    gDlgWindow.x1 = x - 160 + w;
    gDlgWindow.y1 = y - 120;
    gDlgWindow.x2 = x - 160;
    gDlgWindow.y2 = y - 120 + h;
    gDlgWindow.x3 = x - 160 + w;
    gDlgWindow.y3 = y - 120 + h;
    WIDE_DO(gDlgWindow.x0 -= WIDE_COLUMNS; gDlgWindow.x1 += WIDE_COLUMNS;
            gDlgWindow.x2 -= WIDE_COLUMNS; gDlgWindow.x3 += WIDE_COLUMNS;);
    gDlgWindow.r0 = 0;
    gDlgWindow.g0 = 0x32;
    gDlgWindow.b0 = 0x96;
    gDlgWindow.r1 = 0;
    gDlgWindow.g1 = 0x32;
    gDlgWindow.b1 = 0x96;
    gDlgWindow.r2 = 0;
    gDlgWindow.g2 = 0;
    gDlgWindow.b2 = 0;
    gDlgWindow.r3 = 0;
    gDlgWindow.g3 = 0;
    gDlgWindow.b3 = 0;
}

/* US 0x80019890 */
void Debug_SaveScreenshot(void) {
    RECT rect;
    u8 name[32];
    s32 fd;

    if (gActiveBuffer == 0) {
        rect.x = 0;
        rect.y = 0;
        rect.w = 0x140;
        rect.h = 0xF0;
        StoreImage(&rect, PS1_ADDR(0x80600000));
    } else {
        rect.x = 0;
        rect.y = 0xF0;
        rect.w = 0x140;
        rect.h = 0xF0;
        StoreImage(&rect, PS1_ADDR(0x80600000));
    }
    DrawSync(0);
    sprintf(name, gScreenshotNameFormat, gScreenshotCount);
    fd = open(name, 0x202);
    if (fd == -1) {
        printf(gScreenshotErrorDebugText);
        return;
    }
    write(fd, &gScreenshotHeader, 0x14);
    write(fd, PS1_ADDR(0x80600000), 0x25800);
    close(fd);
    gScreenshotCount++;
    printf(gScreenshotDoneDebugFormat, name);
}

/* US 0x8001AF98 */
void Mem_Clear(u8 *buf, s32 size) {
    s32 i;

    printf(gMemClearDebugFormat);
    for (i = 0; i < size; i++) {
        *buf++ = 0;
    }
}

/* US 0x8001AFEC */
void Model_SetAnim(s32 i, s32 j) {
    gModelAnims[i].unk0 = j;
    gModelAnims[i].unk4 = 0;
    gModelAnims[i].unk8 = gModelMotions[i]->e[j].b;
}

/* US 0x8001B06C */
void Model_LoadDragon(s32 arg0, s32 arg1, s32 arg2) {
    s32 *p;
    s32 n;

    File_Load(gDragonFiles[arg1][arg2], PS1_ADDR(0x80160000));
    p = PS1_ADDR(0x80160000);
    n = *p;
    Lzss_Decode((u8 *)PS1_ADDR(0x80160000) + *++p, (u8 *)gModelMeshes[arg0], 0);
    Lzss_Decode((u8 *)PS1_ADDR(0x80160000) + *++p, (u8 *)gModelMotions[arg0], 0);
    p++;
    if (arg0 == 0) {
        Lzss_Decode((u8 *)PS1_ADDR(0x80160000) + *p, D_80051EFC[0], 0);
    }
    for (; n >= 4; n--) {
        Lzss_Decode((u8 *)PS1_ADDR(0x80160000) + *++p, PS1_ADDR(0x80150000), 0);
        Tex_Load(PS1_ADDR(0x80150000), arg0, 0x13);
    }
}

/* US 0x8001B034 */
void Model_LoadGearFiles(void) {
    File_Load(gWeaponsFile, PS1_ADDR(0x80160000));
    File_Load(gReflectorsFile, PS1_ADDR(0x80170000));
}

#define WORK (PS1_ADDR(0x80150000))
#define AL(x) ((x) >> 2 << 2)

/* US 0x800199AC */
void Model_UnpackGear(s32 idx, s32 a, s32 b) {
    u32 *arc;
    u32 *p;
    s32 n;
    u32 *t;

    arc = PS1_ADDR(0x80160004);
    arc += a >> 1;
    /* REFACTOR(count): t holds the place of the archive, and then a place
     * that nothing reads. The second set makes cse forget that p is t + 1,
     * so the first ++p stays a separate add. */
    t = (u32 *)((u8 *)PS1_ADDR(0x80160000) + AL(*arc));
    p = t + 1;
    arc = t;
    t = arc + 1;
    n = *arc;
    Lzss_Decode((u8 *)arc + AL(arc[1]), gWeaponMeshes[idx + 2], 0);
    Lzss_Decode((u8 *)arc + AL(*++p), gWeaponMeshes[idx], 0);
    for (; n >= 3; n--) {
        Lzss_Decode((u8 *)arc + AL(*++p), WORK, 0);
        Tex_Load(WORK, idx, 0x13);
    }
    arc = PS1_ADDR(0x80170004);
    arc += b >> 1;
    t = (u32 *)((u8 *)PS1_ADDR(0x80170000) + AL(*arc));
    p = t + 1;
    arc = t;
    t = arc + 1;
    n = *arc;
    Lzss_Decode((u8 *)arc + AL(arc[1]), gReflectorMeshes[idx], 0);
    for (; n >= 2; n--) {
        Lzss_Decode((u8 *)arc + AL(*++p), WORK, 0);
        Tex_Load(WORK, idx, 0x13);
    }
}

/* US 0x80019B74 */
void Model_LinkObjects(s32 pl, s32 hide0, s32 hide2) {
    u32 *p;
    s32 i;
    s32 n;
    GsDOBJ2 *o;
    s32 cnt;

    if (pl == 1) {
        Model_MoveTexRows(PS1_ADDR(0x8010B008));
        Model_MoveTexRows(PS1_ADDR(0x80119008));
        Model_MoveTexRows(PS1_ADDR(0x80119A88));
        Model_MoveTexRows(PS1_ADDR(0x8011A008));
    }
    p = gModelMeshes[pl];
    i = 0;
    p++;
    GsMapModelingData(p);
    p++;
    n = *p;
    p++;
    for (; i < n; i++) {
        GsLinkObject4(p, &gModelObjs[pl][i], i);
    }
    i = 0;
    o = gModelObjs[pl];
    for (; i <= n; i++) {
        o->coord2 = &gModelPartCoords[pl][i];
        o->attribute = 0x80000000;
        o++;
    }
    i = 0;
    cnt = gModelMeshes[pl][2];
    gModelObjCounts[pl] = cnt;
    for (; i < gModelObjCounts[pl]; i++) {
        gModelObjs[pl][i].attribute &= 0x7FFFFFFF;
    }
    p = gWeaponMeshes[pl];
    p++;
    GsMapModelingData(p);
    GsLinkObject4(p + 2, &gModelObjs[pl][0], 0);
    p = gWeaponMeshes[pl + 2];
    p++;
    GsMapModelingData(p);
    GsLinkObject4(p + 2, &gModelObjs[pl][1], 0);
    if (hide0) {
        gModelObjs[pl][0].attribute = 0x80000000;
        gModelObjs[pl][1].attribute = 0x80000000;
    }
    p = gReflectorMeshes[pl];
    p++;
    GsMapModelingData(p);
    GsLinkObject4(p + 2, &gModelObjs[pl][2], 0);
    if (hide2) {
        gModelObjs[pl][2].attribute = 0x80000000;
    }
}

/* US 0x80019E44 */
void Model_Draw(s32 i, s32 hold) {
    Coord_SetRotation(&gModelRots[i], &gModelCoords[i]);
    Model_PoseAndDraw(gModelAnims[i].unk0, gModelAnims[i].unk4, gModelMotions[i], D_80051EFC[i], i);
#ifdef VERSION_JP
    if (hold == 0) { /* JP does not test gPadPaused. */
#else
    if (hold == 0 && gPadPaused == 0) {
#endif
        if (++gModelAnims[i].unk4 >= gModelAnims[i].unk8) {
            gModelAnims[i].unk4 = 0;
        }
    }
}

/* US 0x80019F28 */
void Model_InitCoords(void) {
    s32 i;

    GsInitCoordinate2(0, &gModelCoords[2]);
    GsInitCoordinate2(&gModelCoords[2], &gModelCoords[0]);
    GsInitCoordinate2(&gModelCoords[0], &gModelCoords[4]);
    GsInitCoordinate2(&gModelCoords[2], &gModelCoords[1]);
    GsInitCoordinate2(&gModelCoords[1], &gModelCoords[5]);
    for (i = 0; i < 100; i++) {
        GsInitCoordinate2(&gModelCoords[0], &gModelPartCoords[0][i]);
        GsInitCoordinate2(&gModelCoords[1], &gModelPartCoords[1][i]);
    }
    gModelStartRot.vz = 0;
    gModelStartRot.vy = 0;
    gModelStartRot.vx = 0;
    gModelRots[0] = gModelStartRot;
    gModelRots[1] = gModelStartRot;
    gModelRots[2] = gModelStartRot;
    gModelRots[3] = gModelStartRot;
}

/* US 0x8001B1A4 */
void Model_MoveTexRows(s32 *p) {
    s32 n;
    s32 i;
    s32 total;
    s32 len;
    s32 v;
    s32 t;
    s32 u;

    n = *p++;
    total = 0;
    for (i = 0; i < n; i++) {
        p += 5;
        total += *p;
        p += 2;
    }
    for (i = 0; i < total; i++) {
        len = ((u8 *)p)[1];
        /* REFACTOR(weight): raises len above p in global allocation */
        do {
            do {
                do {
                    do {
                        len += 1;
                    } while (0);
                } while (0);
            } while (0);
        } while (0);
        if ((*p & 0x04000000) > 0) {
            v = p[2];
            t = p[1] | 0x40000000;
            u = v;
            v &= 0xFFE0FFFF;
            v |= ((((u >> 16) & 0x1F) + 0x10) & 0x1F) << 16;
            p[1] = t;
            p[2] = v;
        }
        p += len;
    }
}

/* The page == 1 arms add 0 to x and 0x100 to y. The compiler drops the store
   of the 0, and the load stays. */
#ifdef VERSION_JP
#define ADD_X_0 rect.x += 0
typedef RECT VRECT;
#else
/* REFACTOR(volatile): on US, a plain rect loses the two loads of x. */
#define ADD_X_0 rect.x
typedef struct {
    volatile s16 x, y;
    s16 w, h;
} VRECT;
#endif

/* US 0x8001A098 */
void Tex_Load(u32 *tim, s32 page, s32 idx) {
    VRECT rect;
    GsIMAGE im;

    GsGetTimInfo(tim + 1, &im);
    gTextures[idx].mode = im.pmode;
    rect.x = im.px;
    gTextures[idx].x = im.px;
    rect.y = im.py;
    gTextures[idx].y = im.py;
    rect.w = im.pw;
    rect.h = im.ph;
    if (page == 1) {
        ADD_X_0;
        gTextures[idx].x += 0;
        rect.y += 0x100;
        gTextures[idx].y += 0x100;
    }
    LoadImage((RECT *)&rect, im.pixel);
    if ((im.pmode >> 3) & 1) {
        rect.x = im.cx;
        gTextures[idx].cx = im.cx;
        rect.y = im.cy;
        gTextures[idx].cy = im.cy;
        rect.w = im.cw;
        rect.h = im.ch;
        if (page == 1) {
            ADD_X_0;
            gTextures[idx].cx += 0;
            rect.y += 0x100;
            gTextures[idx].cy += 0x100;
        }
        LoadImage((RECT *)&rect, im.clut);
    }
}

/* US 0x8001B25C */
void Coord_SetRotation(void *r, GsCOORDINATE2 *c) {
    MATRIX m;

    m.t[0] = c->coord.t[0];
    m.t[1] = c->coord.t[1];
    m.t[2] = c->coord.t[2];
    RotMatrixZYX(r, &m);
    c->coord = m;
    c->flg = 0;
}

/* US 0x8001ACAC */
void Menu_ResetChoiceBox(s32 arg0) {
    gChoiceBox.idx = 0;
    gChoiceBox.state = arg0;
    gChoiceBox.unk8 = 0;
}

/* US 0x8001A1E4: Sprite_Set and Box_Set are inlined. */
s32 Menu_DrawChoiceBox(s32 sel, s32 set, s32 n) {
    s32 cur;
    s32 scale;
    s32 h;
    s32 yoff;
    s32 ret;
    s32 i;

    cur = -1;
    ret = 0;
    switch (gChoiceBox.state) {
    case 0:
        gChoiceBox.idx = 0;
        gChoiceBox.state = 1;
    case 1:
        scale = gChoiceBoxFrames[gChoiceBox.idx].scale;
        h = gChoiceBoxFrames[gChoiceBox.idx].h;
        yoff = 10 - (h - 4) / 2;
#ifndef VERSION_JP /* JP does not test gPadPaused. */
        if (gPadPaused == 0)
#endif
        {
            gChoiceBox.idx++;
        }
        if (gChoiceBox.idx >= 9) {
            gChoiceBox.state = 100;
        }
        break;
    default:
        ret = 1;
        scale = 0x1000;
        h = 0x18;
        yoff = 0;
        cur = sel;
        break;
    }
    WIDE_ANCHOR(WIDE_RIGHT);
    SMOOTH_PLACE(2043, 0, 0);
    for (i = 0; i < n; i++) {
        Sprite_Set(5, 0, 0x2C0, 0x100, 0, 0xC8, i * 24 + 0xB0, 0x40, 0x18, 0, 0x70, 0x380, 0x1E9);
        gSprites[5].scaley = scale;
        gSprites[5].my = 12;
        gSprites[5].y += 12;
        SMOOTH_SPRITE(&gSprites[5], i * 2, 0);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 1);
        Sprite_Set(5, 0, 0x300, 0x100, 0, 0xD0, i * 24 + 0xB4, 0x30, 0x10,
                  gChoiceTextUv[set][i * 2], gChoiceTextUv[set][i * 2 + 1], 0x380, 0x1E4);
        gSprites[5].scaley = scale;
        gSprites[5].my = 8;
        gSprites[5].y += 8;
        SMOOTH_SPRITE(&gSprites[5], i * 2 + 1, 0);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 1);
        if (cur == i) {
            Box_Set(2, 0x40000000, -0xA0, -0x78, 0x3C, h - 4, 0xFF, 0, 0);
        } else {
            Box_Set(2, 0x40000000, -0xA0, -0x78, 0x3C, h - 4, 0, 0, 0);
        }
        gBoxes[2].x = 0x2A;
        gBoxes[2].y = i * 24 + 0x3A + yoff;
        SMOOTH_BOX(100 + i, 0);
        GsSortBoxFill(&gBoxes[2], &gOt0[gActiveBuffer], 1);
    }
    WIDE_ANCHOR(WIDE_CENTER);
    gChoiceBox.unk8 = ret;
    return ret;
}
