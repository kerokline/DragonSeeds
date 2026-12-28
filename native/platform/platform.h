#ifndef PLATFORM_H
#define PLATFORM_H
/*
 * The platform layer of the native build (docs/PLAN.md, section 4). It is our
 * own code. It takes the place of the PsyQ library and of the PS1 hardware.
 *
 * A function here is complete, or it stops the program with a message
 * (CLAUDE.md, rule 4). It never gives an empty result in place of the work.
 */

/* The exit code of Platform_Stop: a part is not ready, or a check is not true. */
#define PLATFORM_EXIT_NOT_READY 3

#if defined(__GNUC__)
#define PLATFORM_NORETURN __attribute__((noreturn))
#define PLATFORM_FORMAT(text, first) __attribute__((format(__printf__, text, first)))
#else
#define PLATFORM_NORETURN
#define PLATFORM_FORMAT(text, first)
#endif

/* Print the name of a library function that is not ready, and stop. */
void Platform_StopAtFunction(const char *name) PLATFORM_NORETURN;

/* Print a message, and stop. The arguments are those of printf. */
void Platform_Stop(const char *format, ...) PLATFORM_FORMAT(1, 2) PLATFORM_NORETURN;

/* Set a function that also gets the message of a stop. The window shows it. */
void Platform_SetStopFunction(void (*function)(const char *message));

/* Tell the player about a problem that the player can correct. The result is 1 to try again, and
   0 to stop. With no window it is always 0. The arguments are those of printf. */
int Platform_AskAgain(const char *format, ...) PLATFORM_FORMAT(1, 2);

/* Set the function that asks the player. */
void Platform_SetAskFunction(int (*function)(const char *message));

/* Stop on a host that cannot use UTF-8 for the paths (windows_utf8.rc). Windows before version
   1903 does not read that setting, and it can then open another file with a similar name. */
void Platform_CheckHost(void);

/* The state of the library function rand (libc2.c). A compare with the emulator
   can read it and set it. It is 0 when the program starts. */
extern unsigned int gRandState;

/* The same as Ps1_MapAddress (ps1_addr.h), but the result is null for an
   address that has no memory here. The caller must stop then. */
void *Ps1_FindAddress(unsigned int address);

/* The PS1 address of a place in that memory, or 0 if the place is not there. */
unsigned int Ps1_AddressOf(const void *place);

/* All bytes of the RAM where the game loads files, 0x8010B000 to 0x801FFFFF (ps1_addr.c). */
#define PS1_RAM_BYTES 0xF5000
void Ps1_GetRam(unsigned char bytes[PS1_RAM_BYTES]);
void Ps1_SetRam(const unsigned char bytes[PS1_RAM_BYTES]);

/* Give the memory PLACE to one more PS1 address. Only Ps1_MapAddress uses it. */
void Ps1_SetPlace(unsigned int address, void *place);

/* The end of a list of GPU packets: the link that the library puts in the last
   tag. Ps1_LinkOf never gives this number. */
#define PS1_LINK_END 0xFFFFFFu

/* The place that a link of a GPU packet names (PS1_LINK in ps1_addr.h). The
   result is null for the link 0. The function stops the program for
   PS1_LINK_END and for a number that Ps1_LinkOf did not give. */
void *Ps1_LinkTarget(unsigned int link);

/* The next new number, and a return to it: the numbers from NEXT on have no place then. renderer.c
   uses the two for the packets of one picture. */
unsigned int Ps1_NextLink(void);
void Ps1_ForgetLinks(unsigned int next);

/* 1 if Ps1_LinkOf gave this number. */
int Ps1_IsLink(unsigned int link);

#endif
