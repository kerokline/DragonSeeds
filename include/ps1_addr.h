#ifndef PS1_ADDR_H
#define PS1_ADDR_H
/*
 * Fixed addresses of the PS1 (docs/PLAN.md, section 4): the scratchpad, the
 * hardware registers, and the places in RAM where the game loads files.
 *
 *   PS1_ADDR(0x80160000)
 *
 * PS1 build (PSX): the plain constant, as a `void *`. It can be in an
 * initializer.
 *
 * Host build: a call. The platform layer defines Ps1_MapAddress. It returns
 * the host memory for that address. It must stop the program for an address
 * that it does not map. It must not return null.
 *
 * Do not use this macro for the address of an object or a function. Use the
 * name of the object.
 */
#ifdef PSX
#define PS1_ADDR(address) ((void *)(address))
#else
void *Ps1_MapAddress(unsigned int address);
#define PS1_ADDR(address) Ps1_MapAddress(address)
#endif

#endif
