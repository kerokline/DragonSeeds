/*
 * The stream functions of LIBCD: the movies.
 *
 * The behavior was read from the library code of the US exe (LIBCD C_002 to C_011 and
 * CDREAD2). The JP objects have the same names.
 *
 * The game gives a ring: SLOTS headers of 32 bytes, and then SLOTS blocks of 2016 bytes.
 * One sector fills one slot. A movie frame is some sectors, one after the other, so that
 * its data is one block. If there is no room for a frame before the end of the ring, the
 * frame starts at slot 0. The first two bytes of a header are the state of the slot.
 *
 * On the PS1 the copy of a sector takes time, and StCdInterrupt ends later. Here it
 * is complete at once. So D_80094BE4, which tells that a sector had to wait for the
 * movie decoder, is always 0.
 */
#include <stddef.h>
#include <string.h>

#include "cd_reads.h"
#include "common.h"
#include "disc_image.h"
#include "frame_clock.h"
#include "interrupts.h"
#include "platform.h"
#include "sound_log.h"

typedef struct {
    u16 state;  /* on the disc: STREAM_ID */
    u16 type;   /* bits 10 to 14: the channel */
    u16 part;   /* the number of this sector in the frame */
    u16 parts;
    u32 frame;
    u32 size;
    u16 width, height;
    u8 rest[12];
} StreamHeader;

typedef char HeaderSizeIsCorrect[sizeof(StreamHeader) == 32 ? 1 : -1];

#define BLOCK_SIZE (DISC_SECTOR_SIZE - (int)sizeof(StreamHeader))
#define STREAM_ID 0x0160

enum {
    SLOT_FREE = 0,
    SLOT_WRAP = 1, /* the next frame is at slot 0 */
    SLOT_READY = 2, /* the first slot of a complete frame */
    SLOT_FILLED = 3,
    SLOT_IN_USE = 4 /* the game has this frame */
};

#define MODE_SPECIAL 0x20 /* not ready */
#define MODE_XA_SOUND 0x40
#define MODE_STREAM 0x100

typedef void (*StreamCallback)(void);

void Psx_StSetRing(void *ring, u32 slots);
void Psx_StUnSetRing(void);
void Psx_StSetStream(u32 mode, u32 firstFrame, u32 endFrame, StreamCallback ready, StreamCallback end);
s32 Psx_StFreeRing(void *data);
s32 Psx_StGetNext(void **data, StreamHeader **header);
void Psx_StCdInterrupt(void);
s32 Psx_CdRead2(s32 mode);

static StreamHeader *sRing;
static u32 sSlots;
static u32 sWrite;      /* the slot of the next sector */
static u32 sFrameStart; /* the first slot of the frame that comes in */
static u32 sRead;       /* the slot of the next frame for the game */
static u32 sPart;       /* the part that must come next */
static u32 sFrame;      /* the frame that comes in, or 0 */

static int sWaitsForStart;
static u32 sFirstFrame, sEndFrame;
static StreamCallback sReadyCallback, sEndCallback;

static u8 *Block(u32 slot)
{
    return (u8 *)&sRing[sSlots] + slot * BLOCK_SIZE;
}

static void FreeSlots(u32 first, u32 count)
{
    u32 i;

    /* The library clears the first four bytes. */
    for (i = 0; i < count; i++) {
        sRing[first + i].state = SLOT_FREE;
        sRing[first + i].type = 0;
    }
}

void Psx_StSetRing(void *ring, u32 slots)
{
    sRing = ring;
    sSlots = slots;
    sRead = 0;
    sFrameStart = 0;
    sWrite = 0;
    sPart = 0;
    sFrame = 0;
    FreeSlots(0, slots);
}

void Psx_StUnSetRing(void)
{
    Cd_SetStreamListener(NULL);
}

/* MODE tells how the movie decoder makes its pixels. The library uses it only to find
   the time of a copy, so it has no effect here. */
void Psx_StSetStream(u32 mode, u32 firstFrame, u32 endFrame, StreamCallback ready, StreamCallback end)
{
    (void)mode;
    sWaitsForStart = 1;
    sFirstFrame = firstFrame;
    sEndFrame = endFrame;
    sReadyCallback = ready;
    sEndCallback = end;
    sPart = 0;
    sFrame = 0;
}

/* Forget the frame that comes in, and the sector of SLOT. */
static void DropFrame(StreamHeader *slot)
{
    sFrame = 0;
    sPart = 0;
    FreeSlots(sFrameStart, sWrite - sFrameStart);
    sWrite = sFrameStart;
    slot->state = SLOT_FREE;
}

static void TakeSector(const unsigned char *data)
{
    StreamHeader *slot = &sRing[sWrite];

    if (slot->state != SLOT_FREE) {
        return; /* the ring is full */
    }
    memcpy(slot, data, sizeof(*slot));
    if (sWaitsForStart && sFirstFrame != 0) {
        if ((slot->frame & 0xFFFF) != sFirstFrame) {
            slot->state = SLOT_FREE;
            return;
        }
        sWaitsForStart = 0;
    }
    if (slot->state != STREAM_ID || (slot->type >> 10 & 0x1F) != 0) {
        slot->state = SLOT_FREE; /* no movie, or another channel */
        return;
    }
    if (slot->part != sPart || (sFrame != 0 && sFrame != (slot->frame & 0xFFFF))) {
        DropFrame(slot);
        return;
    }
    if (slot->part == 0) {
        sFrame = slot->frame & 0xFFFF;
        if (sEndFrame != 0 && sFrame >= sEndFrame) {
            DropFrame(slot);
            sWaitsForStart = 1;
            if (sEndCallback != NULL) {
                sEndCallback();
            }
            return;
        }
        if (sSlots - sWrite - 1 < slot->parts) {
            if (sEndFrame == 0) {
                /* Do not go to the start of the ring: this was the last frame. */
                slot->state = SLOT_WRAP;
                sWaitsForStart = 1;
                if (sEndCallback != NULL) {
                    sEndCallback();
                }
                return;
            }
            if (sRing[0].state != SLOT_FREE) {
                slot->state = SLOT_FREE;
                return;
            }
            slot->state = SLOT_WRAP;
            memcpy(&sRing[0], data, sizeof(sRing[0]));
            slot = &sRing[0];
            sWrite = 0;
        }
        sFrameStart = sWrite;
    }
    memcpy(Block(sWrite), data + sizeof(*slot), BLOCK_SIZE);
    slot->state = SLOT_FILLED;
    sWrite++;
    sPart++;
    if (sPart == slot->parts) {
        sPart = 0;
        sFrame = 0;
        sRing[sFrameStart].state = SLOT_READY;
        sFrameStart = sWrite;
        if (sReadyCallback != NULL) {
            sReadyCallback();
        }
    }
}

/* The game gives back the frame that has its data at DATA. The result is 1 if the game
   does not have that frame. */
s32 Psx_StFreeRing(void *data)
{
    u32 slot = (u32)(((u8 *)data - Block(0)) / BLOCK_SIZE);
    u32 parts = sRing[slot].parts, i;

    if (sRing[slot].state != SLOT_IN_USE) {
        return 1;
    }
    for (i = 0; i < parts; i++) {
        sRing[slot + i].state = SLOT_FREE;
    }
    sRead = slot + parts;
    return 0;
}

/*
 * The result is 0 if a frame is ready, and 1 if not. The game calls this function in a
 * loop, with nothing that waits. On the PS1 the sectors come in that time. So one
 * vertical blank goes by here when no frame is ready.
 */
s32 Psx_StGetNext(void **data, StreamHeader **header)
{
    if (sRing[sRead].state == SLOT_WRAP) {
        if (sEndFrame != 0) {
            sRing[sRead].state = SLOT_FREE;
        }
        sRead = 0;
    }
    if (sRing[sRead].state != SLOT_READY) {
        if (!Interrupt_CanOccur()) {
            Platform_Stop("The game called StGetNext while the interrupts were off. "
                          "The movie frame that it waits for cannot come.");
        }
        Clock_Step();
        return 1;
    }
    sRing[sRead].state = SLOT_IN_USE;
    *data = Block(sRead);
    *header = &sRing[sRead];
    return 0;
}

/* The game calls this function only for a sector that had to wait (see the start). */
void Psx_StCdInterrupt(void)
{
    Platform_Stop("The game called StCdInterrupt, but no sector of the movie waits.");
}

s32 Psx_CdRead2(s32 mode)
{
    if (!(mode & MODE_STREAM) || (mode & MODE_SPECIAL)) {
        Platform_Stop("The game called CdRead2 with the mode 0x%X. "
                      "The native build does not have this mode yet.", (unsigned int)mode);
    }
    if (mode & MODE_XA_SOUND) {
        Sound_LogNoEffect("CdRead2: the sound of the movie");
    }
    Cd_SetStreamListener(TakeSector);
    Cd_StartStream(mode & 0xFF);
    return 1;
}
