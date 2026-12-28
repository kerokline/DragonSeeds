#ifndef FRAME_RECORD_H
#define FRAME_RECORD_H
/*
 * The record of one picture of a battle or of a smooth scene: all that the renderer needs to draw a picture between this one and
 * another one (docs/frame-rate.md, "The record and the renderer").
 *
 * The game side fills a record (smooth_battle.c, arena_record.c). After that, nobody changes it. The renderer
 * (renderer.h) reads two of them. A record holds copies, and it has no pointer that the renderer follows into
 * the memory of the game. The names KEY and OWNER are addresses of the game, and they are only for a compare.
 */
#include "gpu.h"
#include "gs_state.h"
#include "libgte.h"
#include "platform.h"
#include "psyq.h"
#include "smooth.h"

#define RECORD_MODELS_MAX 256
#define RECORD_PARTS_MAX 4096
#define RECORD_NODES_MAX 0x8000
#define RECORD_WORDS_MAX 0x20000 /* of the packets in the list. The packets of the game have 0x5208 words */
#define RECORD_TABLES_MAX 16
#define RECORD_ENTRIES_MAX 0x8000
#define RECORD_ARENA_CALLS_MAX 4
#define PART_WORDS_MAX 13 /* of a POLY_GT4 */

/* The sizes of the packets of the arena in vs.h, in words. arena_record.c checks them. */
#define ARENA_FLOOR_WORDS (441 * 13)
#define ARENA_BACK_WORDS (5 * 10)
#define ARENA_NEAR_WORDS (10 * 10)

/* A model that the game drew with GsSortObject4. */
typedef struct {
    const void *key;
    int isEffect; /* an effect uses the objects of the fighter again */
    u32 attribute;
    u32 tmd;      /* the PS1 address of its table in RAM */
    MATRIX world;
    int light[GTE_BACK_COLOR - GTE_LIGHT]; /* of a scene. A battle has the light of WORLD */
    int table;    /* in TABLES */
    int shift;
} RecordModel;

/* A packet of an effect, a sprite or a box (include/smooth.h). */
typedef struct {
    int effect, fighter, number;
    int placeAge, age;
    SmoothKind kind;
    int isScaled;
    int isGroup, groupX, groupY; /* the place of the thing that the part belongs to (SMOOTH_GROUP) */
    int isSlide;         /* the thing is a panel (SMOOTH_SLIDE): the part has no name of its own */
    double x, y;         /* the parts of a pixel that the packet does not have */
    double corner[4][2]; /* the exact corners of a scaled sprite */
    int node; /* its packet in NODES, or -1 if the list does not have it */
    unsigned int words[PART_WORDS_MAX];
} RecordPart;

/* The list of the packets, with no packet of a model or of the arena: the renderer makes those again. */
typedef struct {
    unsigned int first;   /* the word of its tag in WORDS */
    int table, entry;     /* the entry of a table that this is, or -1 for a packet */
    int hadPart;          /* packets of a model or of the arena came after this one */
} RecordNode;

typedef struct {
    GsOT table; /* its pointers have no meaning here */
    int first;  /* the place of its first entry, if the entries of all tables are in one row */
} RecordTable;

/* The numbers that move the arena, when the game drew it. */
typedef struct {
    int yaw, target[2], scroll[2];
    MATRIX ground;
} ArenaPlace;

/* The objects of JOB/VS.X and the exe that the functions of the arena read. */
typedef struct {
    s32 battleState[30];
    s32 camLine[6];
    GsCOORDINATE2 ground, floor;
    SVECTOR floorRot, stripRot;
    s32 arena, phase, flags;
    u8 topStripUs[2][4];
    u16 bufferTop, ot2Point;
    u32 floorPrims[ARENA_FLOOR_WORDS], backPrims[ARENA_BACK_WORDS], nearPrims[ARENA_NEAR_WORDS];
} ArenaObjects;

enum { ARENA_TABLE_0, ARENA_TABLE_2, ARENA_TABLE_3, ARENA_TABLE_COUNT }; /* gOt0, gOt2 and gOt3 */
enum { ARENA_CLIP_FLOOR, ARENA_DRAW, ARENA_CALL_COUNT };                 /* the functions that draw a part of it */

typedef struct {
    unsigned int number; /* each record of a run has another one, and none has 0 */
    int isGood;          /* the game drew a battle or a smooth scene in this picture */
    int isScene;
    int scale;           /* the pixels for each pixel of the PS1. With 1, the picture has the form of the PS1 (gpu.h) */
    int isCleared;       /* 0 in an evade: the game draws on an old picture */
    int isJp;

    /* The library, when the game drew the fighters. */
    int buffer;
    GsState gs;
    int control[GTE_CONTROL_COUNT];

    RecordModel models[RECORD_MODELS_MAX];
    int modelCount;
    RecordPart parts[RECORD_PARTS_MAX];
    int partCount;

    int arenaCalls[RECORD_ARENA_CALLS_MAX];
    int arenaCallCount;
    ArenaPlace arenaPlace;
    ArenaObjects arena;
    int arenaTables[ARENA_TABLE_COUNT];

    RecordTable tables[RECORD_TABLES_MAX];
    int tableCount, entryCount;
    RecordNode nodes[RECORD_NODES_MAX];
    int nodeCount;
    unsigned int words[RECORD_WORDS_MAX];
    unsigned int wordCount;

    /* The GPU. The pixels are those that the first packet of the list draws on. */
    GpuSettings gpu;
    DRAWENV drawing;
    int shownX, shownY;  /* the place of the picture in the VRAM */
    int columns;         /* the columns at each side (wide.h) */
    int pictureColumns;  /* the same for the picture of the screen (wide_select.h) */
    unsigned short vram[GPU_VRAM_HEIGHT][GPU_VRAM_WIDTH];
    unsigned short sides[GPU_VRAM_HEIGHT][2 * GPU_SIDE_MAX];
    unsigned short kept[GPU_KEPT_LINES][2 * GPU_SIDE_MAX]; /* only if the GPU shows them */

    /* The RAM of the files of the game: the models are there. */
    unsigned char ram[PS1_RAM_BYTES];
} FrameRecord;

#endif
