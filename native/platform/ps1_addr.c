/*
 * The memory of the fixed PS1 addresses (include/ps1_addr.h).
 *
 * Two parts of the PS1 memory have host memory here:
 *
 *   0x8010B000-0x801FFFFF  The RAM where the game loads files. 0x8010B000 is
 *                          the lowest fixed address in the data of the two
 *                          discs and in the game C (D_80051EF4 in
 *                          src/main/data.c). 0x80200000 is the end of the RAM.
 *   0x1F800000-0x1F8003FF  The scratchpad: 1 KB in the CPU.
 *
 * All images but one end before 0x8010B000. The exception is JOB/SM.X of the
 * US disc, which ends at 0x8010DFF0. On the PS1 a file at 0x8010B000 and the
 * end of that image use the same RAM, one after the other. Here the objects of
 * an image are objects of the host, so the two do not share memory.
 *
 * Each other address stops the program: the images, the hardware registers,
 * the other names of the same RAM (0x00000000 and 0xA0000000), and the RAM
 * above 2 MB of a development machine.
 */
#include <stddef.h>

#include "platform.h"
#include "ps1_addr.h"

#define RAM_START 0x8010B000u
#define RAM_END 0x80200000u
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

void *Ps1_MapAddress(unsigned int address)
{
    void *place = Ps1_FindAddress(address);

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
