/*
 * The test of the 3D part of the platform layer: the GTE, the points of LIBGTE, and the
 * coordinate systems and the models of LIBGS.
 *
 *   model-test state        Check the registers, the systems and the packets with invented
 *                           values. It uses no game data.
 *   model-test stop CASE    Do something that must stop the program.
 *   model-test record FILE  Do the calls of a record from the emulator again
 *                           (tools/native/model_record.lua), and compare the results.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gs_state.h"
#include "gte.h"
#include "gte_model.h"
#include "libgpu.h"
#include "libgte.h"
#include "platform.h"
#include "ps1_addr.h"
#include "test_disc.h"

void Psx_GsInitGraph(int width, int height, int flags, int dither, int rgb24);
void Psx_GsInit3D(void);
void Psx_GsClearOt(int offset, int point, GsOT *table);
void Psx_GsSetWorkBase(u8 *base);
int Psx_GsSetRefView2(GsRVIEW2 *view);
void Psx_GsInitCoordinate2(GsCOORDINATE2 *super, GsCOORDINATE2 *c);
void Psx_GsSetLsMatrix(MATRIX *matrix);
void Psx_GsSetLightMatrix(MATRIX *matrix);
void Psx_GsMapModelingData(u32 *model);
void Psx_GsGetLw(GsCOORDINATE2 *c, MATRIX *world);
void Psx_GsGetLs(GsCOORDINATE2 *c, MATRIX *screen);
void Psx_GsGetLws(GsCOORDINATE2 *c, MATRIX *world, MATRIX *screen);
void Psx_GsLinkObject4(u32 *model, GsDOBJ2 *object, int number);
void Psx_GsSortObject4(GsDOBJ2 *object, GsOT *table, int shift, u32 *work);
void Psx_gte_ldv0(const void *r0);
void Psx_gte_ldv1(const void *r0);
void Psx_gte_ldv2(const void *r0);
void Psx_gte_ldv3c(const void *r0);
void Psx_gte_rtps(void);
void Psx_gte_rtpt(void);
void Psx_gte_avsz3(void);
void Psx_gte_stsxy(void *r0);
void Psx_gte_stsxy0(void *r0);
void Psx_gte_stsxy3c(void *r0);
void Psx_gte_stsxy3_ft4(void *r0);
void Psx_gte_stsxy3_gt3(void *r0);
void Psx_gte_stsz(void *r0);
void Psx_gte_stsz3c(void *r0);
void Psx_gte_stszotz(void *r0);
void Psx_gte_stdp(void *r0);

static int sErrors;
static int sLine; /* the line of the record */

/* Print the first errors only: one wrong line can give a thousand of them. */
static void Expect(const char *name, unsigned int is, unsigned int expected)
{
    if (is == expected) {
        return;
    }
    if (sErrors < 20) {
        printf("ERROR: line %d: %s is 0x%X. It must be 0x%X.\n", sLine, name, is, expected);
    }
    sErrors++;
}

/* The places that model_record.lua uses. */
#define BUFFER 0x80140000u
#define MODEL 0x80141000u
#define PACKETS 0x80150000u
#define BUFFER_WORDS 24

/* ---- The check with invented values ---- */

static void CheckOperations(void)
{
    static const SVECTOR points[3] = { { 1, 2, 3, 0 }, { -4, 5, -6, 0 }, { 7, -8, 9, 0 } };
    unsigned int out[9];
    int i;

    Psx_gte_ldv3c(points);
    Expect("VXY1", gGteData[2], 0x0005FFFC);
    Expect("VZ1", gGteData[3], (unsigned int)-6);
    memset(gGteData, 0, sizeof(gGteData));
    Psx_gte_ldv0(&points[0]);
    Psx_gte_ldv1(&points[1]);
    Psx_gte_ldv2(&points[2]);
    Expect("VXY0", gGteData[0], 0x00020001);
    Expect("VXY1", gGteData[2], 0x0005FFFC);
    Expect("VXY2", gGteData[4], 0xFFF80007);
    Expect("VZ2", gGteData[5], 9);

    for (i = 0; i < 3; i++) {
        Gte_SetData(GTE_SXY0 + i, 0x100u + (unsigned int)i);
        Gte_SetData(GTE_SZ1 + i, 0x200u + (unsigned int)i);
    }
    Gte_SetData(GTE_IR0, 0x123);
    memset(out, 0, sizeof(out));
    Psx_gte_stsxy(&out[0]);
    Psx_gte_stsxy0(&out[1]);
    Psx_gte_stsz(&out[2]);
    Psx_gte_stszotz(&out[3]);
    Psx_gte_stdp(&out[4]);
    Expect("the result of stsxy", out[0], 0x102);
    Expect("the result of stsxy0", out[1], 0x100);
    Expect("the result of stsz", out[2], 0x202);
    Expect("the result of stszotz", out[3], 0x80);
    Expect("the result of stdp", out[4], 0x123);
    memset(out, 0, sizeof(out));
    Psx_gte_stsxy3c(&out[0]);
    Psx_gte_stsz3c(&out[3]);
    for (i = 0; i < 3; i++) {
        Expect("a result of stsxy3c", out[i], 0x100u + (unsigned int)i);
        Expect("a result of stsz3c", out[3 + i], 0x200u + (unsigned int)i);
    }
    memset(out, 0, sizeof(out));
    Psx_gte_stsxy3_ft4(out);
    for (i = 0; i < 9; i++) {
        Expect("a word of stsxy3_ft4", out[i], i == 2 || i == 4 || i == 6 ? 0x100u + (unsigned int)(i / 2 - 1) : 0);
    }
    memset(out, 0, sizeof(out));
    Psx_gte_stsxy3_gt3(out);
    for (i = 0; i < 9; i++) {
        Expect("a word of stsxy3_gt3", out[i], i == 2 || i == 5 || i == 8 ? 0x100u + (unsigned int)(i / 3) : 0);
    }

    /* A point on the axis of the camera is at the center. */
    Psx_GsInitGraph(320, 240, 0, 0, 0);
    Gte_SetOffset(160, 120);
    gGteControl[GTE_PROJECTION] = 512;
    gGteControl[GTE_TRANSLATION + 2] = 1024;
    Psx_SetRotMatrix(&gGs.identity);
    memset(out, 0, sizeof(out));
    Psx_gte_ldv0(out);
    Psx_gte_rtps();
    Expect("the place of the center", gGteData[GTE_SXY2], 120u << 16 | 160);
    Expect("the depth of the center", gGteData[GTE_SZ3], 1024);
    Psx_gte_ldv3c(points);
    Psx_gte_rtpt();
    Expect("the depth of the point 1", gGteData[GTE_SZ1], 1027);
    Psx_gte_avsz3();
    Expect("the mean depth", gGteData[GTE_OTZ], (341u * (1027 + 1018 + 1033)) >> 12);
    Psx_SetTransMatrix(&gGs.identity);
}

static void CheckSystems(void)
{
    GsCOORDINATE2 world, arm, hand;
    MATRIX lw, ls;

    Psx_GsInitCoordinate2(NULL, &world);
    Psx_GsInitCoordinate2(&world, &arm);
    Psx_GsInitCoordinate2(&arm, &hand);
    Expect("the first number of a new system", (unsigned int)hand.coord.m[0][0], 0x1000);
    Expect("the parent", hand.super == &arm && arm.super == &world && world.super == NULL, 1);
    Expect("the child", world.sub == &arm && arm.sub == &hand, 1);
    Expect("the state of a new system", hand.flg, 0);
    arm.coord.t[0] = 100;
    hand.coord.t[0] = 20;
    world.coord.t[1] = 7;
    gGs.view = gGs.identity;
    gGs.view.t[2] = 1000;
    Psx_GsGetLws(&hand, &lw, &ls);
    Expect("x in the world", (unsigned int)lw.t[0], 120);
    Expect("y in the world", (unsigned int)lw.t[1], 7);
    Expect("z for the camera", (unsigned int)ls.t[2], 1000);
    Expect("the state of the hand", hand.flg, gGs.frameCount);
    /* The library keeps the matrix until the game sets FLG to 0. */
    hand.coord.t[0] = 30;
    Psx_GsGetLw(&hand, &lw);
    Expect("x with no change of the flag", (unsigned int)lw.t[0], 120);
    hand.flg = 0;
    Psx_GsGetLw(&hand, &lw);
    Expect("x after the change", (unsigned int)lw.t[0], 130);
}

static void CheckState(void)
{
    CheckOperations();
    CheckSystems();
}

/* ---- The stops ---- */

/* A TMD with one object and one primitive with the word FIRST. */
static u32 *SmallModel(u32 first)
{
    static const s16 points[12] = { -50, -50, 0, 0, 50, -50, 0, 0, -50, 50, 0, 0 };
    u32 *model = PS1_ADDR(MODEL);

    memset(model, 0, 0x100);
    model[1] = 1;
    model[2 + 0] = 0x80;
    model[2 + 1] = 3;
    model[2 + 2] = 0x80;
    model[2 + 3] = 3;
    model[2 + 4] = 0x40;
    model[2 + 5] = 1;
    memcpy(&model[2 + 0x20], points, sizeof(points));
    model[2 + 0x10] = first;
    model[2 + 0x11] = 0x21102030;
    model[2 + 0x12] = 0x00010000;
    model[2 + 0x13] = 2;
    return model;
}

static void DrawSmallModel(u32 attribute, int depth, int linked)
{
    static GsOT_TAG entries[16];
    static GsCOORDINATE2 system;
    GsOT table = { 4, entries, 0, 0, NULL };
    GsDOBJ2 object = { 0, NULL, NULL, 0 };
    u32 *model = SmallModel(0x21010304);

    Psx_GsInitGraph(320, 240, 0, 0, 0);
    Psx_GsInit3D();
    Psx_GsClearOt(0, 0, &table);
    Psx_GsSetWorkBase(PS1_ADDR(PACKETS));
    Psx_GsInitCoordinate2(NULL, &system);
    system.coord.t[2] = depth;
    Psx_GsSetLsMatrix(&system.coord);
    gGteControl[GTE_PROJECTION] = 512;
    Psx_GsMapModelingData(model);
    Psx_GsLinkObject4(&model[2], &object, 0);
    if (!linked) {
        *(u16 *)PS1_ADDR(MODEL + 8 + 0x40) = 0;
    }
    object.attribute = attribute;
    Psx_GsSortObject4(&object, &table, 4, PS1_ADDR(0x1F800000));
}

static void Stop(const char *name)
{
    if (strcmp(name, "command") == 0) {
        Gte_Command(0x0170000C);
    } else if (strcmp(name, "register") == 0) {
        Gte_SetData(28, 1);
    } else if (strcmp(name, "primitive") == 0) {
        GsDOBJ2 object;
        u32 *model = SmallModel(0x41010304);

        Psx_GsMapModelingData(model);
        Psx_GsLinkObject4(&model[2], &object, 0);
    } else if (strcmp(name, "memory") == 0) {
        u32 model[9] = { 0, 1, 0, 0, 0, 0, 0, 0, 0 };

        Psx_GsMapModelingData(model);
    } else if (strcmp(name, "divide") == 0) {
        DrawSmallModel(0x200, 500, 1);
    } else if (strcmp(name, "depth") == 0) {
        DrawSmallModel(0, 8000, 1);
    } else if (strcmp(name, "not-linked") == 0) {
        DrawSmallModel(0, 500, 0);
    } else if (strcmp(name, "path") == 0) {
        GsCOORDINATE2 system;
        MATRIX world;

        Psx_GsInitCoordinate2(NULL, &system);
        system.super = &system;
        gGs.frameCount = 1;
        Psx_GsGetLw(&system, &world);
    } else {
        printf("ERROR: no case has the name %s.\n", name);
    }
}

/* ---- The compare with a record ---- */

static char *sText;

static void ReadRecord(const char *path)
{
    FILE *file = fopen(path, "rb");
    long size;

    if (file == NULL || fseek(file, 0, SEEK_END) != 0 || (size = ftell(file)) < 0) {
        printf("ERROR: the test cannot read %s.\n", path);
        exit(2);
    }
    rewind(file);
    sText = malloc((size_t)size + 1);
    if (sText == NULL || fread(sText, 1, (size_t)size, file) != (size_t)size) {
        printf("ERROR: the test cannot read %s.\n", path);
        exit(2);
    }
    sText[size] = '\0';
    fclose(file);
}

static u32 NeedWord(const char **text)
{
    char *end;
    u32 word = (u32)strtoul(*text, &end, 16);

    /* strtoul goes over the end of a line. */
    if (end == *text || memchr(*text, '\n', (size_t)(end - *text)) != NULL) {
        printf("ERROR: the line %d of the record is not complete.\n", sLine);
        exit(2);
    }
    *text = end;
    return word;
}

static void NeedWords(const char **text, void *place, int count)
{
    u32 *words = place;
    int i;

    for (i = 0; i < count; i++) {
        words[i] = NeedWord(text);
    }
}

static void ExpectWords(const char *name, const char **text, const void *place, int count)
{
    int i;

    for (i = 0; i < count; i++) {
        char full[64];
        u32 word;

        memcpy(&word, (const char *)place + i * 4, sizeof(word));
        snprintf(full, sizeof(full), "the word %d of %s", i, name);
        Expect(full, word, NeedWord(text));
    }
}

/* The two bytes after the nine numbers of a MATRIX have no meaning. */
static void ExpectMatrix(const char *name, const char **text, const MATRIX *matrix)
{
    MATRIX copy = *matrix;
    u32 words[8];

    ExpectWords(name, text, &copy, 4);
    words[4] = NeedWord(text);
    Expect(name, (u16)copy.m[2][2], words[4] & 0xFFFF);
    ExpectWords(name, text, copy.t, 3);
}

/* The registers 4, 12 and 20 hold one number of 16 bits, and 26, 27, 29 and 30 too. */
static int IsHalfRegister(int number)
{
    return number == 4 || number == 12 || number == 20 || number == 26 || number == 27 || number == 29 || number == 30;
}

static void ExpectControl(const char **text)
{
    int i;

    for (i = 0; i < GTE_FLAG; i++) {
        u32 mask = IsHalfRegister(i) ? 0xFFFF : 0xFFFFFFFF;
        char name[32];

        snprintf(name, sizeof(name), "the control register %d", i);
        Expect(name, (u32)gGteControl[i] & mask, NeedWord(text) & mask);
    }
}

#define DATA_WORDS 28

static void DoGte(const char *text)
{
    u32 command = NeedWord(&text);
    int i;

    for (i = 0; i < DATA_WORDS; i++) {
        u32 word = NeedWord(&text);

        if (i != 15 && i != 23) {
            Gte_SetData(i, word);
        }
    }
    NeedWords(&text, gGteControl, GTE_FLAG);
    Gte_Command(command);
    for (i = 0; i < DATA_WORDS; i++) {
        char name[48];

        snprintf(name, sizeof(name), "the register %d after 0x%07X", i, command);
        Expect(name, gGteData[i], NeedWord(&text));
    }
    Expect("FLAG", Gte_Flag(), NeedWord(&text));
}

static const char *ReadName(const char *text, char name[32])
{
    int length = 0;

    if (sscanf(text, " %31s%n", name, &length) != 1) {
        printf("ERROR: the line %d of the record has no name.\n", sLine);
        exit(2);
    }
    return text + length;
}

static void DoCall(const char *text)
{
    char name[32];
    u32 a0, a1, a2, result;
    u32 *buffer = PS1_ADDR(BUFFER);
    void *p0, *p1, *p2;
    int hasResult = 1;

    text = ReadName(text, name);
    a0 = NeedWord(&text);
    a1 = NeedWord(&text);
    a2 = NeedWord(&text);
    NeedWords(&text, gGteControl, GTE_FLAG);
    NeedWords(&text, buffer, BUFFER_WORDS);
    p0 = Ps1_FindAddress(a0);
    p1 = Ps1_FindAddress(a1);
    p2 = Ps1_FindAddress(a2);
    result = 0;
    if (strcmp(name, "SetFogNearFar") == 0) {
        Psx_SetFogNearFar((int)a0, (int)a1, (int)a2);
        hasResult = 0;
    } else if (strcmp(name, "ApplyMatrix") == 0) {
        result = Ps1_AddressOf(Psx_ApplyMatrix(p0, p1, p2));
    } else if (strcmp(name, "DpqColor") == 0) {
        Psx_DpqColor(p0, (int)a1, p2);
        hasResult = 0;
    } else if (strcmp(name, "Square0") == 0) {
        result = Ps1_AddressOf(Psx_Square0(p0, p1));
    } else if (strcmp(name, "RotTrans") == 0) {
        Psx_RotTrans(p0, p1, p2);
        hasResult = 0;
    } else if (strcmp(name, "RotMatrixYXZ") == 0) {
        result = Ps1_AddressOf(Psx_RotMatrixYXZ(p0, p1));
    } else if (strcmp(name, "RotMatrixZYX") == 0) {
        result = Ps1_AddressOf(Psx_RotMatrixZYX(p0, p1));
    } else if (strcmp(name, "ratan2") == 0) {
        result = (u32)Psx_ratan2((int)a0, (int)a1);
    } else if (strcmp(name, "GsSetLsMatrix") == 0) {
        Psx_GsSetLsMatrix(p0);
        hasResult = 0;
    } else if (strcmp(name, "GsSetLightMatrix") == 0) {
        Psx_GsSetLightMatrix(p0);
        hasResult = 0;
    } else {
        printf("ERROR: the test does not know the function %s.\n", name);
        exit(2);
    }
    a0 = NeedWord(&text);
    if (hasResult) {
        Expect(name, result, a0);
    }
    ExpectWords(name, &text, buffer, BUFFER_WORDS);
    ExpectControl(&text);
}

#define SYSTEM_MAX 16

/* Read the systems of a line. The result is the last one. */
static GsCOORDINATE2 *ReadSystems(const char **text, GsCOORDINATE2 systems[SYSTEM_MAX], int *count)
{
    int i;

    gGs.frameCount = NeedWord(text);
    *count = (int)NeedWord(text);
    if (*count < 1 || *count > SYSTEM_MAX) {
        printf("ERROR: the line %d of the record has too many systems.\n", sLine);
        exit(2);
    }
    for (i = 0; i < *count; i++) {
        u32 flag = NeedWord(text), parent = NeedWord(text);

        Psx_GsInitCoordinate2(parent == 0 ? NULL : &systems[parent - 1], &systems[i]);
        systems[i].flg = flag;
        NeedWords(text, &systems[i].coord, 8);
        NeedWords(text, &systems[i].workm, 8);
    }
    return &systems[*count - 1];
}

static void ExpectSystems(const char **text, const GsCOORDINATE2 *systems, int count)
{
    int i;

    for (i = 0; i < count; i++) {
        Expect("the flag of a system", systems[i].flg, NeedWord(text));
        ExpectMatrix("the matrix of a system", text, &systems[i].workm);
    }
}

static void DoTree(const char *text)
{
    GsCOORDINATE2 systems[SYSTEM_MAX], *last;
    MATRIX out[2];
    char name[32];
    int count;

    text = ReadName(text, name);
    last = ReadSystems(&text, systems, &count);
    NeedWords(&text, &gGs.view, 8);
    memset(out, 0, sizeof(out));
    if (strcmp(name, "GsGetLw") == 0) {
        Psx_GsGetLw(last, &out[0]);
    } else if (strcmp(name, "GsGetLs") == 0) {
        Psx_GsGetLs(last, &out[0]);
    } else {
        Psx_GsGetLws(last, &out[0], &out[1]);
    }
    ExpectMatrix(name, &text, &out[0]);
    ExpectMatrix(name, &text, &out[1]);
    ExpectSystems(&text, systems, count);
}

static void DoCamera(const char *text)
{
    GsCOORDINATE2 systems[SYSTEM_MAX];
    GsRVIEW2 view;
    int count;

    view.super = ReadSystems(&text, systems, &count);
    NeedWords(&text, &view, 7);
    Psx_GsSetRefView2(&view);
    ExpectMatrix("the view matrix", &text, &gGs.view);
    ExpectSystems(&text, systems, count);
}

static GsDOBJ2 sObject;

static void DoModel(const char *text)
{
    int size = (int)NeedWord(&text);
    u32 *model = PS1_ADDR(MODEL);
    int i;

    NeedWords(&text, model, size);
    Psx_GsMapModelingData(model);
    /* A second call must change nothing. */
    Psx_GsMapModelingData(model);
    for (i = (int)model[1] - 1; i >= 0; i--) {
        if (model[2 + i * 7 + 5] == 0) {
            Psx_GsLinkObject4(&model[2], &sObject, i);
        }
    }
    for (i = 0; i < (int)model[1]; i++) {
        if (model[2 + i * 7 + 5] != 0) {
            Psx_GsLinkObject4(&model[2], &sObject, i);
        }
    }
    ExpectWords("the model", &text, model, size);
}

/* The number of the emulator for a place of the program. */
static u32 HostLink(u32 link)
{
    return link == 0 || link == 0xFFFFFF ? link : PS1_LINK(PS1_ADDR(0x80000000 | link));
}

#define TABLE_LENGTH 12
#define TABLE_START 0x5AFFFFFFu

/* Count the packets of each type, to tell what the record has. */
static int sPackets[256];

static void DoDraw(const char *text)
{
    static u32 entries[1 << TABLE_LENGTH];
    GsOT table = { TABLE_LENGTH, (GsOT_TAG *)(void *)entries, 0, 0, NULL };
    const u32 *packets = PS1_ADDR(PACKETS);
    int shift, count, i, next = 0;

    sObject.attribute = NeedWord(&text);
    shift = (int)NeedWord(&text);
    gGs.lightMode = (s32)NeedWord(&text);
    table.offset = NeedWord(&text);
    NeedWords(&text, gGteControl, GTE_FLAG);
    for (i = 0; i < 1 << TABLE_LENGTH; i++) {
        entries[i] = TABLE_START;
    }
    Psx_GsSetWorkBase(PS1_ADDR(PACKETS));
    Psx_GsSortObject4(&sObject, &table, shift, PS1_ADDR(0x1F800000));
    count = (int)NeedWord(&text);
    Expect("the size of the packets", (u32)(GsOUT_PACKET_P - (const u8 *)packets) / 4, (u32)count);
    for (i = 0; i < count; i++) {
        u32 word = NeedWord(&text);
        char name[48];

        snprintf(name, sizeof(name), "the word %d of the packet 0x%02X", i - next, packets[next + 1] >> 24);
        if (i == next) {
            Expect("the tag of a packet", packets[i], (word & 0xFF000000) | HostLink(word & 0xFFFFFF));
            sPackets[packets[i + 1] >> 24]++;
        } else {
            Expect(name, packets[i], word);
        }
        if (i == next + (int)(packets[next] >> 24)) {
            next = i + 1;
        }
    }
    for (count = (int)NeedWord(&text); count > 0; count--) {
        u32 number = NeedWord(&text), word = NeedWord(&text);

        Expect("an entry of the table", entries[number], (word & 0xFF000000) | HostLink(word & 0xFFFFFF));
        entries[number] = TABLE_START;
    }
    for (i = 0; i < 1 << TABLE_LENGTH; i++) {
        Expect("an entry that must not change", entries[i], TABLE_START);
    }
}

static void CheckRecord(const char *path)
{
    static const struct {
        const char *name;
        void (*act)(const char *text);
    } kinds[] = {
        { "gte ", DoGte }, { "call ", DoCall }, { "tree ", DoTree }, { "camera ", DoCamera },
        { "model ", DoModel }, { "draw ", DoDraw },
    };
    int counts[6] = { 0, 0, 0, 0, 0, 0 };
    const char *text;
    size_t i;

    ReadRecord(path);
    Psx_GsInitGraph(320, 240, 0, 0, 0);
    Psx_GsInit3D();
    for (text = sText; *text != '\0';) {
        const char *end = text + strcspn(text, "\n");

        sLine++;
        if (strncmp(text, "state ", 6) == 0) {
            const char *words = text + 6;

            NeedWords(&words, &gGs.aspect, 8);
        } else if (strncmp(text, "direction ", 10) == 0) {
            const char *words = text + 10;

            NeedWords(&words, &gGs.lightDirection, 8);
        } else {
            for (i = 0; i < 6; i++) {
                if (strncmp(text, kinds[i].name, strlen(kinds[i].name)) == 0) {
                    kinds[i].act(text + strlen(kinds[i].name));
                    counts[i]++;
                    break;
                }
            }
            Expect("a line with no meaning", i == 6, 0);
        }
        text = *end == '\0' ? end : end + 1;
    }
    for (i = 0; i < 6; i++) {
        printf("%d of %s\n", counts[i], kinds[i].name);
        Expect("a kind that is not in the record", counts[i] == 0, 0);
    }
    printf("packets:");
    for (i = 0; i < 256; i++) {
        if (sPackets[i] != 0) {
            printf(" %02X: %d", (unsigned int)i, sPackets[i]);
        }
    }
    printf("\n");
    free(sText);
}

int main(int argc, char **argv)
{
    TakeDisc(&argc, &argv);
    if (argc == 2 && strcmp(argv[1], "state") == 0) {
        CheckState();
    } else if (argc == 3 && strcmp(argv[1], "stop") == 0) {
        Stop(argv[2]);
        return 2;
    } else if (argc == 3 && strcmp(argv[1], "record") == 0) {
        CheckRecord(argv[2]);
    } else {
        printf("Use: model-test us|jp state | stop CASE | record FILE\n");
        return 2;
    }
    printf("%d errors\n", sErrors);
    return sErrors != 0;
}
