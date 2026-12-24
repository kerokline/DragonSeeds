/*
 * The functions of the PsyQ library that the platform layer does not have yet.
 *
 * Each one prints its name and stops the program. It never returns, so its
 * arguments and its result have no effect, and it has no prototype of PsyQ.
 * When you write one of these functions, remove its line here.
 */
#include "platform.h"

#define NOT_READY(name) \
    void Psx_##name(void); \
    void Psx_##name(void) \
    { \
        Platform_StopAtFunction(#name); \
    }

/* LIBAPI: the files of the BIOS */
NOT_READY(lseek)
NOT_READY(read)
NOT_READY(write)
NOT_READY(close)

/* LIBMCRD: the memory card */
NOT_READY(MemCardReadFile)
NOT_READY(MemCardWriteFile)
NOT_READY(MemCardGetDirentry)
NOT_READY(MemCardCreateFile)
NOT_READY(MemCardDeleteFile)
NOT_READY(MemCardFormat)
