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

/*
 * The link of a GPU packet: the 24-bit field of a packet tag that holds the
 * place of the next packet.
 *
 *   tag->addr = PS1_LINK(&packet)
 *
 * PS1 build (PSX): the address as an integer. The field keeps its low 24 bits.
 *
 * Host build: a call. A host pointer has 64 bits and does not go into the
 * field. The platform layer defines Ps1_LinkOf. It returns a number of 24 bits
 * for that place, and the same number each time for the same place. The
 * number for a null pointer is 0. The functions of the platform layer that
 * read an ordering table get the place back with Ps1_LinkTarget (platform.h).
 *
 * Game code can copy the number from one tag to another. It must not use the
 * number as an address.
 */
#ifdef PSX
#define PS1_LINK(place) ((unsigned int)(place))
#else
unsigned int Ps1_LinkOf(const void *place);
#define PS1_LINK(place) Ps1_LinkOf(place)
#endif

/*
 * An index with a flag in bit 31. An address of the PS1 has 32 bits, so the flag falls out
 * of the sum when the size of an entry is even. A host address has 64 bits and keeps it.
 *
 * PS1 build (PSX): the plain index. Host build: the index with no flag.
 */
#ifdef PSX
#define PS1_INDEX(index) (index)
#else
#define PS1_INDEX(index) ((index) & 0x7FFFFFFF)
#endif

#endif
