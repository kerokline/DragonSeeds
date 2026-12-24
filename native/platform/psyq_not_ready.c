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

/* LIBGS: the graphics system */
NOT_READY(GsInitCoordinate2)
NOT_READY(GsSetLsMatrix)
NOT_READY(GsSetLightMatrix)
NOT_READY(GsMapModelingData)
NOT_READY(GsGetLw)
NOT_READY(GsGetLs)
NOT_READY(GsGetLws)
NOT_READY(GsLinkObject4)
NOT_READY(GsSortObject4)

/* LIBGTE: the GTE */
NOT_READY(SetFogNearFar)
NOT_READY(ApplyMatrix)
NOT_READY(DpqColor)
NOT_READY(Square0)
NOT_READY(RotTrans)
NOT_READY(RotMatrixYXZ)
NOT_READY(RotMatrixZYX)
NOT_READY(ratan2)

/* LIBMCRD: the memory card */
NOT_READY(MemCardExist)
NOT_READY(MemCardAccept)
NOT_READY(MemCardReadFile)
NOT_READY(MemCardWriteFile)
NOT_READY(MemCardGetDirentry)
NOT_READY(MemCardSync)
NOT_READY(MemCardCreateFile)
NOT_READY(MemCardDeleteFile)
NOT_READY(MemCardFormat)

/* LIBPAD: the pads */
NOT_READY(PadInfoMode)
NOT_READY(PadSetActAlign)
