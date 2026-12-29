/*
 * The smooth battles and the smooth scenes: the side of the game (smooth_battle.h, and include/smooth.h for the game C).
 *
 * This file fills one record for each picture (frame_record.h). While the game draws, the marks give the camera,
 * the place of each model of the fighters and the effects, the packet of each part of an effect, and the numbers
 * that move the arena. After that, it copies the list of the packets, the VRAM and the models. The renderer draws
 * the pictures between two others from the records (renderer.h, picture_jobs.h). Nothing here changes an object of
 * the game.
 */
#include <string.h>

#include "arena_record.h"
#include "disc_version.h"
#include "frame_clock.h"
#include "libgpu.h"
#include "overlay.h"
#include "picture_jobs.h"
#include "ps1_addr.h"
#include "smooth.h"
#include "smooth_battle.h"
#include "wide.h"
#include "wide_select.h"

#define RANGES_MAX 64
#define PULSE_EFFECT 2049 /* the effect of each SMOOTH_PULSE. The marks in the C have other numbers */

static FrameRecord *sNow, *sBefore; /* null before Smooth_Start */

/* What the record does not hold: the places of the last picture in the memory of the game. */
static const GsOT *sModelTables[RECORD_MODELS_MAX];
static const unsigned int *sPartPackets[RECORD_PARTS_MAX];
/* The packets of the models and the arena: from the first byte to the byte after the last one. */
static struct {
    const u8 *start, *end;
} sRanges[RANGES_MAX];
static int sRangeCount;

static const u8 *sModelStart;
static int sIsEffect;
static int sEffect, sFighter, sPlaceAge;
static int sIsGroup, sGroupX, sGroupY;
static int sIsSlide, sSlide, sSlideX, sSlideY;

static const char *sOverlay; /* the overlay when the program made the picture */
static GpuDisplay sShown; /* the display when the program made the picture */
static int sFrames; /* the vertical blanks after the last picture of the game */
static int sHasBetween, sScale = 1;
static int sHasWhole[2]; /* the renderer draws the picture that the screen shows now, and the next one */

/* ---- The record of a picture ---- */

static void AddRange(const u8 *start, const u8 *end)
{
    if (start == end) {
        return;
    }
    if (sRangeCount == RANGES_MAX) {
        Platform_Stop("A battle has more than %d parts of packets for the smooth picture.", RANGES_MAX);
    }
    sRanges[sRangeCount].start = start;
    sRanges[sRangeCount].end = end;
    sRangeCount++;
}

static void PacketAdded(void *packet)
{
    AddRange(packet, (const u8 *)packet + 1);
}

static void KeepLibrary(void)
{
    sNow->gs = gGs;
    memcpy(sNow->control, gGteControl, sizeof(sNow->control));
    sNow->buffer = gActiveBuffer;
}

/* 1 while the game draws a battle for a record. */
static int IsOn(void)
{
    return sNow != NULL && sNow->isGood;
}

void Smooth_Frame(int isCleared)
{
    if (sNow == NULL) {
        return;
    }
    sNow->isGood = 1;
    sNow->isScene = 0;
    sNow->scale = sScale;
    sNow->isCleared = isCleared;
    sNow->modelCount = 0;
    sNow->partCount = 0;
    sNow->arenaCallCount = 0;
    sRangeCount = 0;
    sIsSlide = 0;
    KeepLibrary();
}

void Smooth_Scene(void)
{
    if (IsOn() && sNow->isScene) {
        return; /* a function of the scene has the mark too, and the picture has parts now */
    }
    Smooth_Frame(1);
    if (sNow != NULL) {
        sNow->isScene = 1;
        sNow->scale = sHasBetween && sScale < SMOOTH_SCENE_SCALE ? SMOOTH_SCENE_SCALE : sScale;
    }
}

static const ArenaRecorder *Recorder(void)
{
    return Version_IsJp() ? &gArenaRecorder_jp : &gArenaRecorder_us;
}

void Smooth_DrawArena(void (*draw)(void), const SmoothArena *arena)
{
    const u8 *start = GsOUT_PACKET_P;
    int i;

    if (!IsOn()) {
        draw();
        return;
    }
    if (sNow->arenaCallCount == RECORD_ARENA_CALLS_MAX) {
        Platform_Stop("A battle has more than %d parts of the arena for the smooth picture.", RECORD_ARENA_CALLS_MAX);
    }
    i = Recorder()->number(draw);
    if (i < 0) {
        Platform_Stop("The renderer does not know a function that draws the arena (arena_record.c).");
    }
    sNow->arenaCalls[sNow->arenaCallCount++] = i;
    sNow->arenaPlace.yaw = *arena->yaw;
    sNow->arenaPlace.ground = arena->ground->coord;
    for (i = 0; i < 2; i++) {
        sNow->arenaPlace.target[i] = *arena->target[i];
    }
    LibGpu_SetPacketListener(PacketAdded);
    draw();
    LibGpu_SetPacketListener(NULL);
    AddRange(start, GsOUT_PACKET_P);
    for (i = 0; i < 2; i++) {
        sNow->arenaPlace.scroll[i] = *arena->scroll[i];
    }
}

static void ObjectDrawn(const GsDOBJ2 *object, GsOT *table, int shift)
{
    RecordModel *model = &sNow->models[sNow->modelCount];

    if (sNow->modelCount == RECORD_MODELS_MAX) {
        Platform_Stop("A battle has more than %d models for the smooth picture.", RECORD_MODELS_MAX);
    }
    sModelTables[sNow->modelCount++] = table;
    model->key = object;
    model->isEffect = sIsEffect;
    model->attribute = object->attribute;
    model->tmd = Ps1_AddressOf(object->tmd);
    if (model->tmd == 0) {
        Platform_Stop("A model of a battle is not in the memory of the PS1.");
    }
    model->world = object->coord2->workm; /* GsGetLw made it immediately before */
    memcpy(model->light, &gGteControl[GTE_LIGHT], sizeof(model->light));
    model->shift = shift;
}

void Smooth_Models(int isOn, int isEffect)
{
    if (!IsOn()) {
        return;
    }
    if (isOn) {
        if (!isEffect) {
            KeepLibrary();
        }
        sIsEffect = isEffect;
        sModelStart = GsOUT_PACKET_P;
    } else {
        AddRange(sModelStart, GsOUT_PACKET_P);
    }
    Gs_SetObjectListener(isOn ? ObjectDrawn : NULL);
}

void Smooth_Place(int effect, int fighter, int age)
{
    sEffect = effect;
    sFighter = fighter;
    sPlaceAge = age;
    sIsGroup = 0;
}

void Smooth_Group(int x, int y)
{
    sIsGroup = 1;
    sGroupX = x;
    sGroupY = y;
}

void Smooth_Slide(int number, int x, int y)
{
    sIsSlide = 1;
    sSlide = number;
    sSlideX = x;
    sSlideY = y;
}

void Smooth_SlideEnd(void)
{
    sIsSlide = 0;
}

void Smooth_Part(void *packet, int number, int age)
{
    RecordPart *part;

    if (!IsOn()) {
        return;
    }
    if (sNow->partCount == RECORD_PARTS_MAX) {
        Platform_Stop("The effects of a battle have more than %d parts for the smooth picture.", RECORD_PARTS_MAX);
    }
    part = &sNow->parts[sNow->partCount];
    sPartPackets[sNow->partCount++] = packet != NULL ? packet : (const void *)GsOUT_PACKET_P;
    part->effect = sEffect;
    part->fighter = sFighter;
    part->placeAge = sPlaceAge;
    part->number = number;
    part->age = age;
    part->kind = SMOOTH_IS_SPRITE;
    part->isScaled = 0;
    part->isGroup = sIsGroup;
    part->groupX = sGroupX;
    part->groupY = sGroupY;
    part->isSlide = 0;
    part->x = 0;
    part->y = 0;
}

/* The library makes a packet now. If it is on a panel and it has no mark, it is a part of the panel. */
static void PacketComes(void)
{
    RecordPart *part;

    if (!sIsSlide || !IsOn() || !sNow->isScene ||
        (sNow->partCount != 0 && sPartPackets[sNow->partCount - 1] == (const void *)GsOUT_PACKET_P)) {
        return;
    }
    Smooth_Part(NULL, 0, 0);
    part = &sNow->parts[sNow->partCount - 1];
    part->effect = sSlide;
    part->fighter = 0;
    part->placeAge = 0;
    part->isGroup = 1;
    part->isSlide = 1;
    part->groupX = sSlideX;
    part->groupY = sSlideY;
}

/* It does not change the place of the marks that come next. */
void Smooth_Pulse(int number, int row)
{
    RecordPart *part;

    if (!IsOn()) {
        return;
    }
    Smooth_Part(NULL, row, 0);
    part = &sNow->parts[sNow->partCount - 1];
    part->effect = PULSE_EFFECT;
    part->fighter = number;
    part->placeAge = 0;
    part->isGroup = 0;
}

SmoothMark Smooth_NextMark(void)
{
    if (!IsOn() || sNow->partCount == 0 || sPartPackets[sNow->partCount - 1] != (const void *)GsOUT_PACKET_P) {
        return SMOOTH_MARK_NONE;
    }
    return sNow->parts[sNow->partCount - 1].isSlide ? SMOOTH_MARK_PANEL : SMOOTH_MARK_PART;
}

int Smooth_HasRecord(void)
{
    return IsOn();
}

void Smooth_Box(int number, int age)
{
    if (IsOn()) {
        Smooth_Part(NULL, number, age);
        sNow->parts[sNow->partCount - 1].kind = SMOOTH_IS_BOX;
    }
}

void Smooth_Sprite(const void *data, int number, int age, SmoothKind kind)
{
    const GsSPRITE *sprite = data;

    if (!IsOn() || sprite->w == 0 || sprite->h == 0) {
        return;
    }
    Smooth_Part(NULL, number, age);
    sNow->parts[sNow->partCount - 1].kind = kind;
}

/* GsSortSprite finds the corners with the GTE, which cuts them to a full pixel. */
void Smooth_Scaled(const void *data, int number, int age, int x)
{
    const GsSPRITE *sprite = data;
    RecordPart *part;
    int i;

    if (!IsOn() || sprite->w == 0 || sprite->h == 0) {
        return;
    }
    Smooth_Part(NULL, number, age);
    part = &sNow->parts[sNow->partCount - 1];
    part->isScaled = 1;
    for (i = 0; i < 4; i++) {
        part->corner[i][0] = (gGteControl[GTE_OFFSET_X] >> 16) + x / 4096.0 +
                             ((i & 1 ? sprite->w : 0) - sprite->mx) * (sprite->scalex / 4096.0);
        part->corner[i][1] = (gGteControl[GTE_OFFSET_Y] >> 16) + sprite->y +
                             ((i & 2 ? sprite->h : 0) - sprite->my) * (sprite->scaley / 4096.0);
    }
}

void Smooth_Fine(int x, int y)
{
    if (IsOn() && sNow->partCount > 0) {
        sNow->parts[sNow->partCount - 1].x = x / 4096.0;
        sNow->parts[sNow->partCount - 1].y = y / 4096.0;
    }
}

/* ---- The copy of the list ---- */

static int IsMadeAgain(const unsigned int *node)
{
    const u8 *place = (const u8 *)node;
    int i;

    for (i = 0; i < sRangeCount; i++) {
        if (place >= sRanges[i].start && place < sRanges[i].end) {
            return 1;
        }
    }
    return 0;
}

/* The number of TABLE in the record. */
static int TableNumber(const GsOT *table)
{
    RecordTable *next = &sNow->tables[sNow->tableCount];
    int i;

    for (i = 0; i < sNow->tableCount; i++) {
        if (sNow->tables[i].table.org == table->org) {
            return i;
        }
    }
    if (sNow->tableCount == RECORD_TABLES_MAX || sNow->entryCount + (1 << table->length) > RECORD_ENTRIES_MAX) {
        Platform_Stop("A battle has too many ordering tables for the smooth picture.");
    }
    next->table = *table;
    next->first = sNow->entryCount;
    sNow->entryCount += 1 << table->length;
    return sNow->tableCount++;
}

static void KeepTables(void)
{
    const GsOT *tables[ARENA_TABLE_COUNT];
    int i;

    sNow->tableCount = 0;
    sNow->entryCount = 0;
    if (sNow->arenaCallCount != 0) {
        Recorder()->copy(&sNow->arena, sNow->buffer, tables);
        for (i = 0; i < ARENA_TABLE_COUNT; i++) {
            sNow->arenaTables[i] = TableNumber(tables[i]);
        }
    }
    for (i = 0; i < sNow->modelCount; i++) {
        sNow->models[i].table = TableNumber(sModelTables[i]);
    }
}

/* If PLACE is an entry of a table, put its table and its number in NODE. */
static void FindEntry(const unsigned int *place, RecordNode *node)
{
    int i;

    node->table = -1;
    node->entry = -1;
    for (i = 0; i < sNow->tableCount; i++) {
        const GsOT *table = &sNow->tables[i].table;
        /* Compare numbers: C does not define < for pointers to two objects. */
        size_t offset = (size_t)place - (size_t)table->org;

        if (offset < sizeof(GsOT_TAG) << table->length) {
            node->table = i;
            node->entry = (int)(offset / sizeof(GsOT_TAG));
            return;
        }
    }
}

/* The places of the packets in the list: a hash table with open addressing. A slot has a number + 1, or 0. */
#define SLOTS (4 * RECORD_NODES_MAX)
static const unsigned int *sPlaces[RECORD_NODES_MAX];
static unsigned short sSlots[SLOTS];

static size_t Slot(const unsigned int *place)
{
    /* The constant is 2^32 divided by the golden ratio. */
    size_t slot = ((unsigned int)((size_t)place >> 2) * 0x9E3779B9u) >> 15;

    while (sSlots[slot] != 0 && sPlaces[sSlots[slot] - 1] != place) {
        slot = (slot + 1) % SLOTS;
    }
    return slot;
}

static void KeepList(const GsOT *table)
{
    const unsigned int *place = (const unsigned int *)(const void *)table->tag;

    memset(sSlots, 0, sizeof(sSlots));
    sNow->nodeCount = 0;
    sNow->wordCount = 0;
    for (;;) {
        unsigned int count = (*place >> 24) + 1, link = PACKET_LINK(*place);

        if (sNow->nodeCount != 0 && IsMadeAgain(place)) {
            sNow->nodes[sNow->nodeCount - 1].hadPart = 1;
        } else {
            RecordNode *node = &sNow->nodes[sNow->nodeCount];

            if (sNow->nodeCount == RECORD_NODES_MAX || sNow->wordCount + count > RECORD_WORDS_MAX) {
                Platform_Stop("The ordering table of a battle has too many packets for the smooth picture.");
            }
            sPlaces[sNow->nodeCount] = place;
            sSlots[Slot(place)] = (unsigned short)++sNow->nodeCount;
            node->hadPart = 0;
            node->first = sNow->wordCount;
            FindEntry(place, node);
            memcpy(&sNow->words[sNow->wordCount], place, count * sizeof(*place));
            sNow->wordCount += count;
        }
        if (link == PS1_LINK_END) {
            return;
        }
        place = Ps1_LinkTarget(link);
        if (place == NULL) {
            Platform_Stop("A packet of the ordering table has the link 0. The list has no end.");
        }
    }
}

/* Call it after KeepList. */
static void KeepParts(void)
{
    int i;

    for (i = 0; i < sNow->partCount; i++) {
        RecordPart *part = &sNow->parts[i];
        unsigned int count = *sPartPackets[i] >> 24;

        if (count == 0 || count >= PART_WORDS_MAX) {
            Platform_Stop("A part of the effect %d has a packet of %u words.", part->effect, count);
        }
        memcpy(part->words, sPartPackets[i], (count + 1) * sizeof(part->words[0]));
        part->node = (int)sSlots[Slot(sPartPackets[i])] - 1;
    }
}

/* ---- The end of a record ---- */

static void KeepPixels(void)
{
    memcpy(sNow->vram, gGpuVram, sizeof(sNow->vram));
    memcpy(sNow->sides, gGpuSides, sizeof(sNow->sides));
}

static void KeepGpu(void)
{
    if (sNow->isCleared) {
        KeepPixels();
    }
    Gpu_GetSettings(&sNow->gpu);
    if (sNow->gpu.showsKept) {
        Gpu_GetKeptSides(sNow->kept);
    }
    sNow->drawing = GsDRAWENV;
    /* GsSwapDispBuff came before GsDrawOt, so the list draws in the buffer that is active now. */
    sNow->shownX = PSDBASEX[gActiveBuffer];
    sNow->shownY = PSDBASEY[gActiveBuffer];
    sNow->columns = Wide_Columns();
    sNow->pictureColumns = Wide_PictureColumns();
}

/* In an evade, the game draws on an old picture, and so does the renderer. */
static void PictureStarts(void)
{
    if (sNow->isGood && !sNow->isCleared) {
        KeepPixels();
    }
}

/* The game drew a picture, and the screen shows the one before from now on. */
static void PictureDrawn(const GsOT *table)
{
    static unsigned int number;
    int count;

    sFrames = 0;
    sShown = *Gpu_GetDisplay();
    sOverlay = Overlay_Current();
    Jobs_NextStep();
    sHasWhole[0] = sHasWhole[1];
    sHasWhole[1] = 0;
    if (sNow->isGood) {
        sNow->number = ++number;
        sNow->isJp = Version_IsJp();
        KeepTables();
        KeepList(table);
        KeepParts();
        KeepGpu();
        Ps1_GetRam(sNow->ram);
        count = !sBefore->isGood || sBefore->isScene != sNow->isScene ? 0 : sNow->isCleared ? 1 : JOB_PICTURES_MAX;
        /* At double speed, the game itself has 60 pictures a second (40 in an evade), and the renderer would have half the time. */
        count = sHasBetween && !Clock_IsFastStep() ? count : 0;
        sHasWhole[1] = sNow->scale > 1;
        if (count != 0 || sHasWhole[1]) {
            Jobs_Draw(sBefore, sNow, count, sHasWhole[1]);
        }
    }
    Jobs_Release(sBefore);
    sBefore = sNow;
    sNow = Jobs_NewRecord();
}

/* ---- The pictures ---- */

void Smooth_Start(int hasThread, int hasBetween, int scale, const GpuFineDrawer *drawer)
{
    sHasBetween = hasBetween;
    sScale = scale;
    Jobs_Start(hasThread, hasBetween && scale < SMOOTH_SCENE_SCALE ? SMOOTH_SCENE_SCALE : scale, drawer);
    sBefore = Jobs_NewRecord();
    sNow = Jobs_NewRecord();
    Gs_SetDrawListeners(PictureStarts, PictureDrawn);
    Gs_SetPacketListener(PacketComes);
}

void Smooth_NextFrame(void)
{
    sFrames++;
}

/* The game can change the screen with no new picture, for a load or a movie. */
static int IsShown(void)
{
    const char *image = Overlay_Current();

    return sNow != NULL && image != NULL && sOverlay != NULL && strcmp(image, sOverlay) == 0 &&
           memcmp(&sShown, Gpu_GetDisplay(), sizeof(sShown)) == 0;
}

const DisplayPicture *Smooth_LastPicture(int number)
{
    if (sNow == NULL) {
        return NULL;
    }
    Jobs_Wait();
    return IsShown() && number < Jobs_ReadyCount() ? Jobs_Picture(number) : NULL;
}

const DisplayPicture *Smooth_WholePicture(void)
{
    if (sNow == NULL) {
        return NULL;
    }
    Jobs_Wait();
    return IsShown() ? Jobs_WholePicture() : NULL;
}

/* If the renderer is late for more vertical blanks than this, the picture of the game comes back. */
#define MOST_LATE 4

const DisplayPicture *Smooth_Picture(void)
{
    static DisplayPicture last; /* with no pixels */
    static int late;
    /* The picture of the game has the first vertical blank. The last one stays if the game is late. */
    int number = sFrames - 2, ready;
    const DisplayPicture *picture;

    if (!IsShown()) {
        last.number = 0;
        return NULL;
    }
    ready = Jobs_ReadyCount();
    picture = number < 0 || ready == 0 ? Jobs_WholePicture() : Jobs_Picture(number < ready ? number : ready - 1);
    if (picture != NULL) {
        last.width = picture->width;
        last.height = picture->height;
        last.scale = picture->scale;
        last.number = picture->number;
        late = 0;
        return picture;
    }
    /* A picture with large pixels between two fine ones is worse than the last one again. */
    if (sHasWhole[0] && last.number != 0 && last.scale > 1 && late < MOST_LATE) {
        late++;
        return &last;
    }
    last.number = 0;
    return NULL;
}
