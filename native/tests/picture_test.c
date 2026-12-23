/*
 * The test of the picture part of the platform layer: the model of the GPU, LIBGPU,
 * and the parts of LIBGS and LIBGTE that the start of the game uses.
 *
 *   picture-test state        Check the VRAM, the display and the ordering tables
 *                             with invented values. It uses no game data.
 *   picture-test stop CASE    Do something that must stop the program.
 *   picture-test record FILE  Do the start of the game again with a record from the
 *                             emulator (tools/native/picture_record.lua). Compare
 *                             the words to the GPU, the state and the VRAM.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gpu.h"
#include "gs_state.h"
#include "libgpu.h"
#include "libgte.h"
#include "platform.h"
#include "ps1_addr.h"

void Psx_GsInitGraph(int width, int height, int flags, int dither, int rgb24);
void Psx_GsInit3D(void);
void Psx_GsDefDispBuff(int x0, int y0, int x1, int y1);
void Psx_GsSetOrign(int x, int y);
int Psx_GsGetActiveBuff(void);
void Psx_GsSwapDispBuff(void);
void Psx_GsClearOt(int offset, int point, GsOT *table);
void Psx_GsDrawOt(GsOT *table);
GsOT *Psx_GsSortOt(GsOT *from, GsOT *to);
void Psx_GsSortClear(int r, int g, int b, GsOT *table);
void Psx_GsSetProjection(int distance);
void Psx_GsSetLightMode(int mode);
void Psx_GsSetFogParam(GsFOGPARAM *fog);
void Psx_GsSetAmbient(int r, int g, int b);
int Psx_GsSetFlatLight(int id, GsF_LIGHT *light);
int Psx_GsSetRefView2(GsRVIEW2 *view);

static int sErrors;

/* Print the first errors only: one wrong line can give a thousand of them. */
static void Error(const char *name, unsigned int is, unsigned int expected)
{
    if (sErrors < 20) {
        printf("ERROR: %s is 0x%X. It must be 0x%X.\n", name, is, expected);
    }
    sErrors++;
}

static void Expect(const char *name, unsigned int is, unsigned int expected)
{
    if (is != expected) {
        Error(name, is, expected);
    }
}

/* ---- The words that go to the GPU ---- */

#define WORD_MAX 4096

typedef struct {
    unsigned int words[WORD_MAX];
    int count;
} WordList;

static WordList sSent[2]; /* GP0 and GP1 */

static void Record(int port, unsigned int word)
{
    WordList *list = &sSent[port];

    if (list->count == WORD_MAX) {
        Platform_Stop("The test sent more than %d words to the GPU.", WORD_MAX);
    }
    list->words[list->count++] = word;
}

/* ---- The check with invented values ---- */

static void CheckImages(void)
{
    static unsigned int image[6], back[6];
    RECT rect = { 100, 50, 3, 3 };
    RECT wide = { 1022, 511, 4, 2 };
    RECT empty = { 0, 0, 0, 4 };
    int i;

    for (i = 0; i < 6; i++) {
        image[i] = 0x10001u * (unsigned int)(i + 1) + 0x01000000u;
    }
    Expect("the result of LoadImage", (unsigned int)Psx_LoadImage(&rect, image), 0);
    Expect("the pixel (100, 50)", gGpuVram[50][100], 0x0001);
    Expect("the pixel (101, 50)", gGpuVram[50][101], 0x0101);
    Expect("the pixel (100, 51)", gGpuVram[51][100], 0x0102);
    Expect("the pixel (102, 52)", gGpuVram[52][102], 0x0005);
    Expect("the pixel (103, 50)", gGpuVram[50][103], 0);
    Psx_StoreImage(&rect, back);
    for (i = 0; i < 4; i++) {
        Expect("a word of StoreImage", back[i], image[i]);
    }
    /* The count of the pixels is odd, so half of the last word is not used. */
    Expect("the last word of StoreImage", back[4], image[4] & 0xFFFF);
    Expect("the word after the image", back[5], 0);

    Psx_MoveImage(&rect, 200, 60);
    Expect("the pixel (202, 62)", gGpuVram[62][202], 0x0005);
    Expect("the result of LoadImage with no pixel", (unsigned int)Psx_LoadImage(&empty, image), 0xFFFFFFFF);
    Expect("the result of MoveImage with no pixel", (unsigned int)Psx_MoveImage(&empty, 0, 0), 0xFFFFFFFF);

    /* A copy goes on at the other side of the VRAM. */
    Psx_LoadImage(&wide, image);
    Expect("the pixel (1023, 511)", gGpuVram[511][1023], 0x0101);
    Expect("the pixel (0, 511)", gGpuVram[511][0], 0x0002);
    Expect("the pixel (1, 0)", gGpuVram[0][1], 0x0104);
}

static void CheckClear(void)
{
    RECT even = { 64, 100, 64, 2 };
    RECT odd = { 5, 200, 7, 1 };

    /* 0x60 needs the area. ClearImage keeps the settings of the game. */
    Gpu_Write(0xE3000000 | 20 << 10 | 10);
    Gpu_Write(0xE4000000 | 30 << 10 | 12);
    Gpu_Write(0xE5000000 | 2 << 11 | 3);
    Psx_ClearImage(&even, 0xFF, 0, 8);
    Expect("the pixel (64, 100)", gGpuVram[100][64], 0x041F);
    Expect("the pixel (127, 101)", gGpuVram[101][127], 0x041F);
    Expect("the pixel (128, 100)", gGpuVram[100][128], 0);
    Psx_ClearImage(&odd, 0, 0xF8, 0);
    Expect("the pixel (4, 200)", gGpuVram[200][4], 0);
    Expect("the pixel (5, 200)", gGpuVram[200][5], 0x03E0);
    Expect("the pixel (11, 200)", gGpuVram[200][11], 0x03E0);
    Expect("the pixel (12, 200)", gGpuVram[200][12], 0);

    /* The rectangle has the size 5 x 5 at (8, 18), and the area cuts it. */
    Gpu_Write(0x600000F8);
    Gpu_Write(16 << 16 | 5);
    Gpu_Write(5 << 16 | 5);
    Expect("the pixel (9, 20)", gGpuVram[20][9], 0);
    Expect("the pixel (10, 19)", gGpuVram[19][10], 0);
    Expect("the pixel (10, 20)", gGpuVram[20][10], 0x001F);
    Expect("the pixel (12, 22)", gGpuVram[22][12], 0x001F);
    Expect("the pixel (13, 22)", gGpuVram[22][13], 0);

    /* The mask bit: set it, and then keep the pixels that have it. */
    Gpu_Write(0xE6000001);
    Gpu_Write(0x600000F8);
    Gpu_Write(16 << 16 | 7);
    Gpu_Write(5 << 16 | 1);
    Expect("the pixel (10, 21) with the mask", gGpuVram[21][10], 0x801F);
    Gpu_Write(0xE6000002);
    Gpu_Write(0x6000F800);
    Gpu_Write(16 << 16 | 5);
    Gpu_Write(5 << 16 | 5);
    Expect("the pixel (10, 21) after the mask", gGpuVram[21][10], 0x801F);
    Expect("the pixel (11, 21) after the mask", gGpuVram[21][11], 0x03E0);
    Gpu_Write(0xE6000000);
}

/* Draw TABLE, and compare the first word of each packet that is not of the library. */
static void ExpectPackets(const char *name, GsOT *table, const char *expected)
{
    char found[32];
    int count = 0;
    int i;

    sSent[0].count = 0;
    Gpu_SetListener(Record);
    Psx_GsDrawOt(table);
    Gpu_SetListener(NULL);
    for (i = 0; i < sSent[0].count && count < 31; i++) {
        if (sSent[0].words[i] >> 8 == 0xE20000) {
            found[count++] = (char)(sSent[0].words[i] & 0xFF);
        }
    }
    found[count] = '\0';
    if (strcmp(found, expected) != 0) {
        printf("ERROR: the packets of %s are \"%s\". They must be \"%s\".\n", name, found, expected);
        sErrors++;
    }
}

static void CheckTables(void)
{
    static GsOT_TAG tags[3][4];
    static unsigned int packets[5][2];
    GsOT first = { 2, tags[0], 0, 0, NULL };
    GsOT second = { 2, tags[1], 0, 0, NULL };
    GsOT empty = { 2, tags[2], 0, 0, NULL };
    int i;

    for (i = 0; i < 5; i++) {
        packets[i][0] = 1u << 24;
        packets[i][1] = 0xE2000000u | (unsigned int)('a' + i);
    }
    Psx_GsClearOt(0, 0, &first);
    Psx_GsClearOt(4, 6, &second);
    ExpectPackets("an empty table", &first, "");
    Psx_AddPrim(&tags[0][0], packets[0]);
    Psx_AddPrim(&tags[0][3], packets[1]);
    Psx_AddPrim(&tags[0][3], packets[2]);
    ExpectPackets("the first table", &first, "cba");
    Psx_AddPrim(&tags[1][1], packets[3]);
    Psx_AddPrim(&tags[1][2], packets[4]);
    ExpectPackets("the second table", &second, "ed");

    /* The point 6 of the second table goes to the entry 2 of the first one. */
    first.offset = 4;
    Psx_GsSortOt(&second, &first);
    ExpectPackets("the two tables", &first, "cbeda");
    /* An empty table adds nothing. */
    Psx_GsClearOt(0, 5, &empty);
    Psx_GsSortOt(&empty, &first);
    ExpectPackets("the table after an empty one", &first, "cbeda");
}

static void CheckFrames(void)
{
    static GsOT_TAG tags[4];
    GsOT table = { 2, tags, 0, 0, NULL };
    const GpuDisplay *display = Gpu_GetDisplay();

    Psx_GsInitGraph(320, 240, 4, 0, 0);
    Psx_GsDefDispBuff(0, 0, 320, 240);
    Psx_GsSetOrign(160, 120);
    Psx_SetDispMask(0);
    Expect("the display after SetDispMask(0)", (unsigned int)display->on, 0);
    Psx_GsClearOt(0, 0, &table);
    Psx_GsSortClear(0, 0, 0xFF, &table);
    Psx_GsDrawOt(&table);
    Expect("the pixel (319, 239) after GsSortClear", gGpuVram[239][319], 0x7C00);
    Expect("the pixel (320, 240) after GsSortClear", gGpuVram[240][320], 0);

    Psx_GsSwapDispBuff();
    Expect("the active buffer", (unsigned int)Psx_GsGetActiveBuff(), 1);
    Expect("the display after GsSwapDispBuff", (unsigned int)display->on, 1);
    Expect("the x of the display", (unsigned int)display->x, 0);
    Expect("the x of the drawing offset", (unsigned int)D_80097278.ofs[0], 480);
    Expect("the y of the clip area", (unsigned int)D_80097278.clip.y, 240);
    Psx_GsClearOt(0, 0, &table);
    Psx_GsSortClear(0xFF, 0, 0, &table);
    Psx_GsDrawOt(&table);
    Expect("the pixel (320, 240) of the second buffer", gGpuVram[240][320], 0x001F);
    Psx_GsSwapDispBuff();
    Expect("the active buffer after two changes", (unsigned int)Psx_GsGetActiveBuff(), 0);
    Expect("the x of the second display", (unsigned int)display->x, 320);
    Expect("the y of the second display", (unsigned int)display->y, 240);
}

static void CheckState(void)
{
    Psx_ResetGraph(0);
    CheckImages();
    CheckClear();
    CheckTables();
    CheckFrames();
}

/* ---- The cases that stop the program ---- */

static void Stop(const char *name)
{
    static unsigned int packet[2];

    Psx_ResetGraph(0);
    if (strcmp(name, "command") == 0) {
        Gpu_Write(0x20000000); /* a triangle of one color */
    } else if (strcmp(name, "link-0") == 0) {
        LibGpu_DrawOTag(packet);
    } else if (strcmp(name, "loop") == 0) {
        packet[0] = PS1_LINK(packet);
        LibGpu_DrawOTag(packet);
    } else {
        printf("ERROR: there is no case \"%s\".\n", name);
        exit(2);
    }
    printf("ERROR: the program did not stop.\n");
    exit(1);
}

/* ---- The compare with a record ---- */

static char *sText;

/* The lines of one name, in the order of the record. */
typedef struct {
    const char *name;
    const char *at;
    int count;
} Lines;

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

/* The text after the name in the next line of that name, or null. */
static const char *NextLine(Lines *lines)
{
    const char *at = lines->at == NULL ? sText : lines->at;
    size_t length = strlen(lines->name);

    while (*at != '\0') {
        const char *end = at + strcspn(at, "\n");
        const char *text = at;

        at = *end == '\0' ? end : end + 1;
        if (strncmp(text, lines->name, length) == 0 && text[length] == ' ') {
            lines->at = at;
            lines->count++;
            return text + length;
        }
    }
    lines->at = at;
    return NULL;
}

/* Read the next number of a line. The result is 0 at the end of the line. */
static int NextWord(const char **text, unsigned int *word)
{
    char *end;

    while (**text == ' ') {
        (*text)++;
    }
    if (**text == '\0' || **text == '\n' || **text == '\r') {
        return 0;
    }
    *word = (unsigned int)strtoul(*text, &end, 16);
    if (end == *text) {
        printf("ERROR: a line of the record has a wrong number.\n");
        exit(2);
    }
    *text = end;
    return 1;
}

static unsigned int NeedWord(const char **text)
{
    unsigned int word = 0;

    if (!NextWord(text, &word)) {
        printf("ERROR: a line of the record is not complete.\n");
        exit(2);
    }
    return word;
}

static int HexDigit(char c)
{
    return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1;
}

/* Compare the SIZE bytes of an object with the next bytes of a line. SKIP is the
   place of two bytes that have no meaning, or -1. */
static void CompareBytes(const char *name, const char **text, const void *object, int size, int skip)
{
    const unsigned char *bytes = object;
    int i;

    while (**text == ' ') {
        (*text)++;
    }
    for (i = 0; i < size; i++) {
        int high = HexDigit((*text)[0]);
        int low = high < 0 ? -1 : HexDigit((*text)[1]);

        if (low < 0) {
            printf("ERROR: the bytes of %s in the record are not complete.\n", name);
            exit(2);
        }
        *text += 2;
        if (skip >= 0 && (i == skip || i == skip + 1)) {
            continue;
        }
        if (bytes[i] != high * 16 + low) {
            char place[64];

            snprintf(place, sizeof(place), "the byte 0x%X of %s", (unsigned int)i, name);
            Error(place, bytes[i], (unsigned int)(high * 16 + low));
        }
    }
}

/* The two bytes after the nine numbers of a MATRIX have no meaning. */
#define MATRIX_GAP 0x12

static void DoViews(void)
{
    Lines lines = { "view", NULL, 0 };
    const char *text;

    while ((text = NextLine(&lines)) != NULL) {
        GsRVIEW2 view;

        view.vpx = (s32)NeedWord(&text);
        view.vpy = (s32)NeedWord(&text);
        view.vpz = (s32)NeedWord(&text);
        view.vrx = (s32)NeedWord(&text);
        view.vry = (s32)NeedWord(&text);
        view.vrz = (s32)NeedWord(&text);
        view.rz = (s32)NeedWord(&text);
        view.super = NULL;
        Expect("the result of GsSetRefView2", (unsigned int)Psx_GsSetRefView2(&view), NeedWord(&text));
        CompareBytes("the screen matrix", &text, &gGs.screen, 0x20, MATRIX_GAP);
        CompareBytes("the view matrix", &text, &gGs.view, 0x20, MATRIX_GAP);
    }
    printf("%d calls of GsSetRefView2\n", lines.count);
    Expect("no call of GsSetRefView2", lines.count == 0, 0);
}

static void DoLights(void)
{
    Lines lines = { "light", NULL, 0 };
    const char *text;

    while ((text = NextLine(&lines)) != NULL) {
        int id = (int)NeedWord(&text);
        GsF_LIGHT light;
        unsigned int color;

        light.vx = (s32)NeedWord(&text);
        light.vy = (s32)NeedWord(&text);
        light.vz = (s32)NeedWord(&text);
        color = NeedWord(&text);
        light.r = (u8)color;
        light.g = (u8)(color >> 8);
        light.b = (u8)(color >> 16);
        Expect("the result of GsSetFlatLight", (unsigned int)Psx_GsSetFlatLight(id, &light), NeedWord(&text));
        CompareBytes("the light direction", &text, &gGs.lightDirection, 0x20, MATRIX_GAP);
        CompareBytes("the light color", &text, &gGs.lightColor, 0x20, MATRIX_GAP);
    }
    printf("%d calls of GsSetFlatLight\n", lines.count);
    Expect("no call of GsSetFlatLight", lines.count == 0, 0);
}

static void CompareState(void)
{
    const struct {
        const char *name;
        const void *object;
        int size;
        int skip;
    } objects[] = {
        { "env", &D_80097278, 0x5C, -1 },
        { "disp", &D_800972D8, 0x14, -1 },
        { "bufferX", D_80097260, 4, -1 },
        { "bufferY", D_80097264, 4, -1 },
        { "packetX", gGs.packetX, 4, -1 },
        { "packetY", gGs.packetY, 4, -1 },
        { "origin", gGs.origin, 4, -1 },
        { "position", gGs.position, 4, -1 },
        { "clip", &gGs.clip, 8, -1 },
        { "count", &gGs.frameCount, 4, -1 },
        { "active", &D_800972FC, 2, -1 },
        { "gpuOffset", &gGs.offsetInGpu, 2, -1 },
        { "width", &gGs.width, 4, -1 },
        { "height", &gGs.height, 4, -1 },
        { "lightMode", &gGs.lightMode, 4, -1 },
        { "direction", &gGs.lightDirection, 0x20, MATRIX_GAP },
        { "color", &gGs.lightColor, 0x20, MATRIX_GAP },
        { "ls", &gGs.screen, 0x20, MATRIX_GAP },
        { "identity", &gGs.identity, 0x20, MATRIX_GAP },
        { "ws", &gGs.view, 0x20, MATRIX_GAP },
        { "aspect", &gGs.aspect, 0x20, MATRIX_GAP },
    };
    const int count = (int)(sizeof(objects) / sizeof(objects[0]));
    Lines states = { "state", NULL, 0 };
    Lines registers = { "gte", NULL, 0 };
    const char *text;
    int i;

    while ((text = NextLine(&states)) != NULL) {
        for (i = 0; i < count; i++) {
            size_t length = strlen(objects[i].name);

            if (strncmp(text + 1, objects[i].name, length) == 0 && text[1 + length] == ' ') {
                text += 1 + length;
                CompareBytes(objects[i].name, &text, objects[i].object, objects[i].size, objects[i].skip);
                break;
            }
        }
        Expect("a state line with a name that the test does not know", i == count, 0);
    }
    Expect("the count of the state lines", (unsigned int)states.count, (unsigned int)count);

    text = NextLine(&registers);
    if (text == NULL) {
        printf("ERROR: the record has no gte line.\n");
        exit(2);
    }
    for (i = 0; i < GTE_CONTROL_COUNT; i++) {
        char name[40];

        snprintf(name, sizeof(name), "the GTE control register %d", i);
        Expect(name, (unsigned int)gGteControl[i], NeedWord(&text));
    }
}

/* Compare the words that the test sent to one port, from FIRST. */
static void CompareSent(const char *name, int port, int first)
{
    Lines lines = { name, NULL, 0 };
    const char *text;
    int at = first;

    while ((text = NextLine(&lines)) != NULL) {
        unsigned int word;

        while (NextWord(&text, &word)) {
            Expect(name, at < sSent[port].count ? sSent[port].words[at] : 0xFFFFFFFF, word);
            at++;
        }
    }
    Expect("the count of the words to the GPU", (unsigned int)sSent[port].count, (unsigned int)at);
    printf("%d words of \"%s\" lines\n", at - first, name);
    Expect("no line in the record", lines.count == 0, 0);
}

static void DoLoads(void)
{
    Lines lines = { "load", NULL, 0 };
    const char *text;

    while ((text = NextLine(&lines)) != NULL) {
        RECT rect;
        unsigned int *words;
        int count, i;

        rect.x = (s16)NeedWord(&text);
        rect.y = (s16)NeedWord(&text);
        rect.w = (s16)NeedWord(&text);
        rect.h = (s16)NeedWord(&text);
        count = (rect.w * rect.h + 1) / 2;
        words = malloc((size_t)count * sizeof(*words) + 1);
        if (words == NULL) {
            printf("ERROR: no memory for an image.\n");
            exit(2);
        }
        for (i = 0; i < count; i++) {
            words[i] = NeedWord(&text);
        }
        Psx_LoadImage(&rect, words);
        free(words);
    }
    printf("%d images\n", lines.count);
}

/* Read the VRAM lines of one name. A line that is not in the record is all zero. */
static void ReadVram(const char *name, unsigned short vram[GPU_VRAM_HEIGHT][GPU_VRAM_WIDTH])
{
    Lines lines = { name, NULL, 0 };
    const char *text;

    memset(vram, 0, sizeof(gGpuVram));
    while ((text = NextLine(&lines)) != NULL) {
        unsigned int y = NeedWord(&text);
        int x, digit;

        text++;
        for (x = 0; x < GPU_VRAM_WIDTH && y < GPU_VRAM_HEIGHT; x++) {
            for (digit = 0; digit < 4; digit++, text++) {
                if (HexDigit(*text) < 0) {
                    printf("ERROR: the line %u of the VRAM in the record is not complete.\n", y);
                    exit(2);
                }
                vram[y][x] = (unsigned short)(vram[y][x] << 4 | HexDigit(*text));
            }
        }
    }
    printf("%d lines of \"%s\"\n", lines.count, name);
}

static void CompareVram(void)
{
    static unsigned short expected[GPU_VRAM_HEIGHT][GPU_VRAM_WIDTH];
    int x, y;

    ReadVram("end", expected);
    for (y = 0; y < GPU_VRAM_HEIGHT; y++) {
        for (x = 0; x < GPU_VRAM_WIDTH; x++) {
            if (gGpuVram[y][x] != expected[y][x]) {
                char name[40];

                snprintf(name, sizeof(name), "the pixel (%d, %d)", x, y);
                Error(name, gGpuVram[y][x], expected[y][x]);
            }
        }
    }
}

/* The calls of the game, from Game_Main to the first picture. */
static void CheckRecord(const char *path)
{
    static GsOT_TAG tags[16];
    GsOT table = { 4, tags, 0, 0, NULL };
    GsFOGPARAM fog = { -6400, 0x1400000, 0, 0, 0 };

    ReadRecord(path);
    ReadVram("start", gGpuVram);
    Gpu_SetListener(Record);
    Psx_GsInitGraph(320, 240, 4, 0, 0);
    Psx_GsDefDispBuff(0, 0, 0, 0);
    Psx_GsInit3D();
    Psx_GsSetOrign(160, 120);
    Psx_GsClearOt(0, 0, &table);
    Psx_GsSetProjection(1000);
    DoViews();
    DoLights();
    Psx_GsSetAmbient(0x80, 0x80, 0x80);
    Psx_GsSetLightMode(0);
    Psx_GsSetFogParam(&fog);
    CompareState();
    Psx_SetDispMask(0);
    Psx_GsSortClear(0, 0, 0, &table);
    Psx_DrawSync(0);
    Psx_GsDrawOt(&table);
    Gpu_SetListener(NULL);
    CompareSent("list", 0, 0);
    /* The record does not have the reset, because ResetGraph writes it directly. */
    Expect("the first word to the control port", sSent[1].words[0], 0);
    CompareSent("control", 1, 1);
    DoLoads();
    CompareVram();
    free(sText);
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "state") == 0) {
        CheckState();
    } else if (argc == 3 && strcmp(argv[1], "stop") == 0) {
        Stop(argv[2]);
    } else if (argc == 3 && strcmp(argv[1], "record") == 0) {
        CheckRecord(argv[2]);
    } else {
        printf("Use: picture-test state | stop CASE | record FILE\n");
        return 2;
    }
    if (sErrors != 0) {
        printf("%d errors.\n", sErrors);
        return 1;
    }
    printf("The picture part is correct.\n");
    return 0;
}
