/*
 * The memory of the fixed PS1 addresses (include/ps1_addr.h).
 *
 * Two parts of the PS1 memory have host memory here:
 *
 *   0x8010B000-0x801FFFFF  The RAM where the game loads files. 0x8010B000 is
 *                          the lowest fixed address in the data of the two
 *                          discs and in the game C (gModelMeshes in
 *                          src/main/data.c). 0x80200000 is the end of the RAM.
 *   0x1F800000-0x1F8003FF  The scratchpad: 1 KB in the CPU.
 *
 * All images but one end before 0x8010B000. The exception is JOB/SM.X of the
 * US disc, which ends at 0x8010DFF0. On the PS1 a file at 0x8010B000 and the
 * end of that image use the same RAM, one after the other. Here the objects of
 * an image are objects of the host, so the two do not share memory.
 *
 * One more address can have host memory: the start of the overlays (Ps1_SetPlace,
 * overlay.c). Only that address has it, and not the addresses after it. Data of the
 * disc cannot name it, so Ps1_FindAddress does not know it.
 *
 * Each other address stops the program: the rest of the images, the hardware registers,
 * the other names of the same RAM (0x00000000 and 0xA0000000), and the RAM
 * above 2 MB of a development machine.
 *
 * This file also has the links of the GPU packets (PS1_LINK). A link is a
 * number of 24 bits that names a place in host memory. The first place gets
 * the number 1, the next new place gets 2, and so on. A place keeps its
 * number until the program ends, so a tag that stays in an ordering table
 * stays correct. The game makes its packets in fixed buffers, so the count of
 * places has a limit.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "platform.h"
#include "ps1_addr.h"

#define RAM_START 0x8010B000u
#define RAM_END (RAM_START + PS1_RAM_BYTES)
#define SCRATCHPAD_START 0x1F800000u
#define SCRATCHPAD_END 0x1F800400u

/* The start of each part has the alignment of its PS1 address. */
static unsigned char sRam[RAM_END - RAM_START] __attribute__((aligned(4096)));
static unsigned char sScratchpad[SCRATCHPAD_END - SCRATCHPAD_START] __attribute__((aligned(4096)));

static const struct {
    unsigned int start, end;
    unsigned char *memory;
} sParts[] = {
    { RAM_START, RAM_END, sRam },
    { SCRATCHPAD_START, SCRATCHPAD_END, sScratchpad },
};

#define PART_COUNT (sizeof(sParts) / sizeof(sParts[0]))

void *Ps1_FindAddress(unsigned int address)
{
    size_t i;

    for (i = 0; i < PART_COUNT; i++) {
        if (address >= sParts[i].start && address < sParts[i].end) {
            return sParts[i].memory + (address - sParts[i].start);
        }
    }
    return NULL;
}

void Ps1_GetRam(unsigned char bytes[PS1_RAM_BYTES])
{
    memcpy(bytes, sRam, sizeof(sRam));
}

void Ps1_SetRam(const unsigned char bytes[PS1_RAM_BYTES])
{
    memcpy(sRam, bytes, sizeof(sRam));
}

static unsigned int sPlaceAddress;
static void *sPlace;

void Ps1_SetPlace(unsigned int address, void *place)
{
    sPlaceAddress = address;
    sPlace = place;
}

void *Ps1_MapAddress(unsigned int address)
{
    void *place = sPlace != NULL && address == sPlaceAddress ? sPlace : Ps1_FindAddress(address);

    if (place == NULL) {
        Platform_Stop("The game used the PS1 address 0x%08X. "
                      "The native build has no memory for this address.", address);
    }
    return place;
}

unsigned int Ps1_AddressOf(const void *place)
{
    size_t i;

    for (i = 0; i < PART_COUNT; i++) {
        /* Compare numbers: C does not define < for pointers to two objects. */
        size_t offset = (size_t)place - (size_t)sParts[i].memory;

        if (offset < sParts[i].end - sParts[i].start) {
            return sParts[i].start + (unsigned int)offset;
        }
    }
    return 0;
}

/* sLinkPlaces[n] is the place of the link n. Entry 0 is the null pointer. */
static const void **sLinkPlaces;
static unsigned int sLinkCount = 1;
static unsigned int sLinkRoom;

/* A hash table with open addressing: each slot holds a link, or 0. */
static unsigned int *sLinkSlots;
static size_t sLinkSlotCount;

static size_t LinkSlot(const void *place)
{
    uint64_t key = (uint64_t)(uintptr_t)place;

    /* The constant is 2^64 divided by the golden ratio. */
    key *= UINT64_C(0x9E3779B97F4A7C15);
    return (size_t)(key >> 32) & (sLinkSlotCount - 1);
}

static void LinkPutSlot(unsigned int link)
{
    size_t slot = LinkSlot(sLinkPlaces[link]);

    while (sLinkSlots[slot] != 0) {
        slot = (slot + 1) & (sLinkSlotCount - 1);
    }
    sLinkSlots[slot] = link;
}

static void LinkGrow(void)
{
    unsigned int link;
    unsigned int room = sLinkRoom == 0 ? 4096 : sLinkRoom * 2;
    const void **places = realloc(sLinkPlaces, room * sizeof(*places));
    unsigned int *slots;

    if (places == NULL) {
        Platform_Stop("No memory for the links of %u GPU packets.", room);
    }
    if (sLinkRoom == 0) {
        places[0] = NULL;
    }
    sLinkPlaces = places;
    sLinkRoom = room;

    /* The slot count is a power of 2, and two times the room or more. */
    free(sLinkSlots);
    sLinkSlotCount = (size_t)room * 2;
    slots = calloc(sLinkSlotCount, sizeof(*slots));
    if (slots == NULL) {
        Platform_Stop("No memory for the links of %u GPU packets.", room);
    }
    sLinkSlots = slots;
    for (link = 1; link < sLinkCount; link++) {
        LinkPutSlot(link);
    }
}

unsigned int Ps1_LinkOf(const void *place)
{
    size_t slot;

    if (place == NULL) {
        return 0;
    }
    if (sLinkCount >= sLinkRoom) {
        LinkGrow();
    }
    for (slot = LinkSlot(place); sLinkSlots[slot] != 0; slot = (slot + 1) & (sLinkSlotCount - 1)) {
        if (sLinkPlaces[sLinkSlots[slot]] == place) {
            return sLinkSlots[slot];
        }
    }
    if (sLinkCount >= PS1_LINK_END) {
        Platform_Stop("The game made links to more than %u places. A link has 24 bits.", PS1_LINK_END - 1);
    }
    sLinkPlaces[sLinkCount] = place;
    sLinkSlots[slot] = sLinkCount;
    return sLinkCount++;
}

int Ps1_IsLink(unsigned int link)
{
    return link != 0 && link < sLinkCount;
}

void *Ps1_LinkTarget(unsigned int link)
{
    if (link == 0) {
        return NULL;
    }
    if (link >= sLinkCount) {
        Platform_Stop("The link 0x%06X of a GPU packet names no place.", link);
    }
    return (void *)sLinkPlaces[link];
}

unsigned int Ps1_NextLink(void)
{
    return sLinkCount;
}

/* The last number goes first. No other place moved to a later slot because of it, so its slot can be empty again. */
void Ps1_ForgetLinks(unsigned int next)
{
    while (sLinkCount > next) {
        size_t slot = LinkSlot(sLinkPlaces[--sLinkCount]);

        while (sLinkSlots[slot] != sLinkCount) {
            slot = (slot + 1) & (sLinkSlotCount - 1);
        }
        sLinkSlots[slot] = 0;
    }
}
