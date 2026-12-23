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
NOT_READY(_bu_init)
NOT_READY(open)
NOT_READY(lseek)
NOT_READY(read)
NOT_READY(write)
NOT_READY(close)

/* LIBCD: the CD */
NOT_READY(StSetRing)
NOT_READY(CdSync)
NOT_READY(CdControl)
NOT_READY(CdControlB)
NOT_READY(CdIntToPos)
NOT_READY(CdPosToInt)
NOT_READY(CdSearchFile)
NOT_READY(CdRead)
NOT_READY(CdReadSync)
NOT_READY(CdRead2)
NOT_READY(StUnSetRing)
NOT_READY(StSetStream)
NOT_READY(StFreeRing)
NOT_READY(StGetNext)
NOT_READY(StCdInterrupt)

/* LIBDS: the CD, with a queue */
NOT_READY(DsInit)
NOT_READY(DsCommand)
NOT_READY(DsPacket)
NOT_READY(DsFlush)
NOT_READY(DsSystemStatus)
NOT_READY(DsMix)
NOT_READY(DsIntToPos)
NOT_READY(DsPosToInt)
NOT_READY(DsSetDebug)
NOT_READY(DsControl)
NOT_READY(DsControlB)
NOT_READY(DsGetToc)

/* LIBGPU: the GPU */
NOT_READY(SetDefDispEnv)
NOT_READY(SetDumpFnt)
NOT_READY(FntLoad)
NOT_READY(FntOpen)
NOT_READY(FntFlush)
NOT_READY(FntPrint)
NOT_READY(ResetGraph)
NOT_READY(SetDispMask)
NOT_READY(DrawSync)
NOT_READY(ClearImage)
NOT_READY(LoadImage)
NOT_READY(StoreImage)
NOT_READY(MoveImage)
NOT_READY(PutDispEnv)
NOT_READY(SetDrawArea)
NOT_READY(GetTPage)
NOT_READY(GetClut)
NOT_READY(AddPrim)
NOT_READY(SetSemiTrans)
NOT_READY(SetShadeTex)
NOT_READY(SetPolyFT4)
NOT_READY(SetPolyG4)
NOT_READY(SetPolyGT4)

/* LIBGS: the graphics system */
NOT_READY(GsSortLine)
NOT_READY(GsSortBoxFill)
NOT_READY(GsSortPoly)
NOT_READY(GsSortSprite)
NOT_READY(GsSortFastSprite)
NOT_READY(GsInitGraph)
NOT_READY(GsInitGraph2)
NOT_READY(GsSortClear)
NOT_READY(GsGetActiveBuff)
NOT_READY(GsSwapDispBuff)
NOT_READY(GsSetOrign)
NOT_READY(GsInitCoordinate2)
NOT_READY(GsSetLsMatrix)
NOT_READY(GsSetLightMatrix)
NOT_READY(GsDefDispBuff)
NOT_READY(GsInit3D)
NOT_READY(GsMapModelingData)
NOT_READY(GsSetProjection)
NOT_READY(GsSetFlatLight)
NOT_READY(GsSetLightMode)
NOT_READY(GsSetFogParam)
NOT_READY(GsSetAmbient)
NOT_READY(GsDrawOt)
NOT_READY(GsClearOt)
NOT_READY(GsSortOt)
NOT_READY(GsGetTimInfo)
NOT_READY(GsSetWorkBase)
NOT_READY(GsDefDispBuff2)
NOT_READY(GsSetRefView2)
NOT_READY(GsGetLw)
NOT_READY(GsGetLs)
NOT_READY(GsGetLws)
NOT_READY(GsLinkObject4)
NOT_READY(GsSortObject4)

/* LIBGTE: the GTE */
NOT_READY(rsin)
NOT_READY(rcos)
NOT_READY(SetFogNearFar)
NOT_READY(SquareRoot0)
NOT_READY(ApplyMatrix)
NOT_READY(TransMatrix)
NOT_READY(ScaleMatrix)
NOT_READY(SetRotMatrix)
NOT_READY(SetTransMatrix)
NOT_READY(SetFarColor)
NOT_READY(DpqColor)
NOT_READY(Square0)
NOT_READY(RotTrans)
NOT_READY(RotMatrixYXZ)
NOT_READY(RotMatrixZYX)
NOT_READY(ratan2)
NOT_READY(RotMatrix)

/* LIBMCRD: the memory card */
NOT_READY(MemCardInit)
NOT_READY(MemCardStart)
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
NOT_READY(PadStartCom)
NOT_READY(PadGetState)
NOT_READY(PadInfoMode)
NOT_READY(PadSetActAlign)
NOT_READY(PadSetAct)
NOT_READY(PadInitDirect)

/* LIBPRESS: the movie decoder */
NOT_READY(DecDCTReset)
NOT_READY(DecDCTin)
NOT_READY(DecDCTout)
NOT_READY(DecDCToutCallback)
NOT_READY(DecDCTvlc)
