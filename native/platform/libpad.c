/*
 * LIBPAD, and the start of LIBMCRD and of the card driver of the BIOS.
 *
 * The behavior was read from the library code of the two discs. No input device is
 * ready, so each port has no controller. The functions that read more from a
 * controller, and those that use a card, are not ready (psyq_not_ready.c).
 */
#include <stddef.h>

#include "interrupts.h"
#include "psyq.h"

int Psx_EnterCriticalSection(void);
void Psx_ExitCriticalSection(void);

void Psx_PadInitDirect(u8 *port0, u8 *port1);
void Psx_PadStartCom(void);
void Psx_MemCardInit(int shared);
void Psx_MemCardStart(void);
void Psx__bu_init(void);

/* The first byte of a buffer: the answer of the port. The others follow. */
#define PORT_NO_ANSWER 0xFF

static u8 *sPorts[2];

void Psx_PadInitDirect(u8 *port0, u8 *port1)
{
    int i;

    sPorts[0] = port0;
    sPorts[1] = port1;
    for (i = 0; i < 2; i++) {
        sPorts[i][0] = PORT_NO_ANSWER;
        sPorts[i][1] = 0;
    }
}

/* It runs before the VBlank callbacks. */
static void ReadPorts(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (sPorts[i] != NULL) {
            sPorts[i][0] = PORT_NO_ANSWER;
        }
    }
}

/* Read the ports in each vertical blank. The function turns the interrupts on. */
void Psx_PadStartCom(void)
{
    Psx_EnterCriticalSection();
    Interrupt_SetBiosVBlankHandler(ReadPorts);
    Psx_ExitCriticalSection();
}

/*
 * These three start the driver of the memory card. They have no result that the
 * game can see. The driver works only after a command, and each function that gives
 * a command stops the program. So there is no state to set.
 */
void Psx_MemCardInit(int shared)
{
    (void)shared; /* 1 if the pads and the cards use one driver: LIBPAD does it here */
}

void Psx_MemCardStart(void)
{
}

void Psx__bu_init(void)
{
}
