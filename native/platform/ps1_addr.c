/*
 * The fixed PS1 addresses of the game (include/ps1_addr.h). The native build
 * has no memory for them yet, so each address stops the program.
 */
#include "platform.h"
#include "ps1_addr.h"

void *Ps1_MapAddress(unsigned int address)
{
    Platform_Stop("The game used the PS1 address 0x%08X. "
                  "The native build does not have this address yet.", address);
}
