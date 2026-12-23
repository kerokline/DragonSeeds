#ifndef PSYQ_API_H
#define PSYQ_API_H
/*
 * The names of the PsyQ library functions in the native build.
 *
 * The game C calls these functions by their PsyQ names. Some of the names are
 * also in the C library of the host: open, read, rand, printf. A call from the
 * game must never go there. So each name gets the prefix Psx_, and the platform
 * layer defines each function with the prefix.
 *
 * The rename headers (tools/native/names.py) include this file, and the build
 * gives them to each C file of the game. The PS1 build does not use this file.
 * Do not include it in a file of the platform layer.
 *
 * The list is the list of docs/sdk.md, "What the game code calls (US)", and
 * memcpy. It has no float helpers of LIBMATH: the host compiler does that work.
 * The two discs call the same functions.
 */

/* LIBAPI: the BIOS */
#define _bu_init Psx__bu_init
#define EnterCriticalSection Psx_EnterCriticalSection
#define ExitCriticalSection Psx_ExitCriticalSection
#define open Psx_open
#define lseek Psx_lseek
#define read Psx_read
#define write Psx_write
#define close Psx_close

/* LIBC2: the C library */
#define atoi Psx_atoi
#define bcopy Psx_bcopy
#define bzero Psx_bzero
#define memset Psx_memset
#define rand Psx_rand
#define strcat Psx_strcat
#define strcmp Psx_strcmp
#define strcpy Psx_strcpy
#define strncat Psx_strncat
#define strncmp Psx_strncmp
#define strncpy Psx_strncpy
#define printf Psx_printf
#define sprintf Psx_sprintf
#define memcpy Psx_memcpy

/* LIBCD: the CD */
#define StSetRing Psx_StSetRing
#define CdSync Psx_CdSync
#define CdControl Psx_CdControl
#define CdControlB Psx_CdControlB
#define CdIntToPos Psx_CdIntToPos
#define CdPosToInt Psx_CdPosToInt
#define CdSearchFile Psx_CdSearchFile
#define CdRead Psx_CdRead
#define CdReadSync Psx_CdReadSync
#define CdRead2 Psx_CdRead2
#define StUnSetRing Psx_StUnSetRing
#define StSetStream Psx_StSetStream
#define StFreeRing Psx_StFreeRing
#define StGetNext Psx_StGetNext
#define StCdInterrupt Psx_StCdInterrupt

/* LIBDS: the CD, with a queue */
#define DsInit Psx_DsInit
#define DsCommand Psx_DsCommand
#define DsPacket Psx_DsPacket
#define DsFlush Psx_DsFlush
#define DsSystemStatus Psx_DsSystemStatus
#define DsMix Psx_DsMix
#define DsIntToPos Psx_DsIntToPos
#define DsPosToInt Psx_DsPosToInt
#define DsSetDebug Psx_DsSetDebug
#define DsControl Psx_DsControl
#define DsControlB Psx_DsControlB
#define DsGetToc Psx_DsGetToc

/* LIBETC: the callbacks */
#define VSync Psx_VSync
#define ResetCallback Psx_ResetCallback
#define DMACallback Psx_DMACallback

/* LIBGPU: the GPU */
#define SetDefDispEnv Psx_SetDefDispEnv
#define SetDumpFnt Psx_SetDumpFnt
#define FntLoad Psx_FntLoad
#define FntOpen Psx_FntOpen
#define FntFlush Psx_FntFlush
#define FntPrint Psx_FntPrint
#define ResetGraph Psx_ResetGraph
#define SetDispMask Psx_SetDispMask
#define DrawSync Psx_DrawSync
#define ClearImage Psx_ClearImage
#define LoadImage Psx_LoadImage
#define StoreImage Psx_StoreImage
#define MoveImage Psx_MoveImage
#define PutDispEnv Psx_PutDispEnv
#define SetDrawArea Psx_SetDrawArea
#define GetTPage Psx_GetTPage
#define GetClut Psx_GetClut
#define AddPrim Psx_AddPrim
#define SetSemiTrans Psx_SetSemiTrans
#define SetShadeTex Psx_SetShadeTex
#define SetPolyFT4 Psx_SetPolyFT4
#define SetPolyG4 Psx_SetPolyG4
#define SetPolyGT4 Psx_SetPolyGT4

/* LIBGS: the graphics system */
#define GsSortLine Psx_GsSortLine
#define GsSortBoxFill Psx_GsSortBoxFill
#define GsSortPoly Psx_GsSortPoly
#define GsSortSprite Psx_GsSortSprite
#define GsSortFastSprite Psx_GsSortFastSprite
#define GsInitGraph Psx_GsInitGraph
#define GsInitGraph2 Psx_GsInitGraph2
#define GsSortClear Psx_GsSortClear
#define GsGetActiveBuff Psx_GsGetActiveBuff
#define GsSwapDispBuff Psx_GsSwapDispBuff
#define GsSetOrign Psx_GsSetOrign
#define GsInitCoordinate2 Psx_GsInitCoordinate2
#define GsSetLsMatrix Psx_GsSetLsMatrix
#define GsSetLightMatrix Psx_GsSetLightMatrix
#define GsDefDispBuff Psx_GsDefDispBuff
#define GsInit3D Psx_GsInit3D
#define GsMapModelingData Psx_GsMapModelingData
#define GsSetProjection Psx_GsSetProjection
#define GsSetFlatLight Psx_GsSetFlatLight
#define GsSetLightMode Psx_GsSetLightMode
#define GsSetFogParam Psx_GsSetFogParam
#define GsSetAmbient Psx_GsSetAmbient
#define GsDrawOt Psx_GsDrawOt
#define GsClearOt Psx_GsClearOt
#define GsSortOt Psx_GsSortOt
#define GsGetTimInfo Psx_GsGetTimInfo
#define GsSetWorkBase Psx_GsSetWorkBase
#define GsDefDispBuff2 Psx_GsDefDispBuff2
#define GsSetRefView2 Psx_GsSetRefView2
#define GsGetLw Psx_GsGetLw
#define GsGetLs Psx_GsGetLs
#define GsGetLws Psx_GsGetLws
#define GsLinkObject4 Psx_GsLinkObject4
#define GsSortObject4 Psx_GsSortObject4

/* LIBGTE: the GTE */
#define rsin Psx_rsin
#define rcos Psx_rcos
#define SetFogNearFar Psx_SetFogNearFar
#define SquareRoot0 Psx_SquareRoot0
#define ApplyMatrix Psx_ApplyMatrix
#define TransMatrix Psx_TransMatrix
#define ScaleMatrix Psx_ScaleMatrix
#define SetRotMatrix Psx_SetRotMatrix
#define SetTransMatrix Psx_SetTransMatrix
#define SetFarColor Psx_SetFarColor
#define DpqColor Psx_DpqColor
#define Square0 Psx_Square0
#define RotTrans Psx_RotTrans
#define RotMatrixYXZ Psx_RotMatrixYXZ
#define RotMatrixZYX Psx_RotMatrixZYX
#define ratan2 Psx_ratan2
#define RotMatrix Psx_RotMatrix

/* LIBMCRD: the memory card */
#define MemCardInit Psx_MemCardInit
#define MemCardStart Psx_MemCardStart
#define MemCardExist Psx_MemCardExist
#define MemCardAccept Psx_MemCardAccept
#define MemCardReadFile Psx_MemCardReadFile
#define MemCardWriteFile Psx_MemCardWriteFile
#define MemCardGetDirentry Psx_MemCardGetDirentry
#define MemCardSync Psx_MemCardSync
#define MemCardCreateFile Psx_MemCardCreateFile
#define MemCardDeleteFile Psx_MemCardDeleteFile
#define MemCardFormat Psx_MemCardFormat

/* LIBPAD: the pads */
#define PadStartCom Psx_PadStartCom
#define PadGetState Psx_PadGetState
#define PadInfoMode Psx_PadInfoMode
#define PadSetActAlign Psx_PadSetActAlign
#define PadSetAct Psx_PadSetAct
#define PadInitDirect Psx_PadInitDirect

/* LIBSN: the start code */
#define __main Psx___main

/* LIBSND: the sound */
#define SsSeqClose Psx_SsSeqClose
#define SsSeqSetCrescendo Psx_SsSeqSetCrescendo
#define SsSeqSetDecrescendo Psx_SsSeqSetDecrescendo
#define SsEnd Psx_SsEnd
#define SsInit Psx_SsInit
#define SsSeqOpen Psx_SsSeqOpen
#define SsSeqPause Psx_SsSeqPause
#define SsSeqPlay Psx_SsSeqPlay
#define SsQuit Psx_SsQuit
#define SsSeqReplay Psx_SsSeqReplay
#define SsSetMVol Psx_SsSetMVol
#define SsStart2 Psx_SsStart2
#define SsSetSerialVol Psx_SsSetSerialVol
#define SsSetTableSize Psx_SsSetTableSize
#define SsSetTickMode Psx_SsSetTickMode
#define SsVoKeyOff Psx_SsVoKeyOff
#define SsVoKeyOn Psx_SsVoKeyOn
#define SsSeqSetVol Psx_SsSeqSetVol
#define SsUtAllKeyOff Psx_SsUtAllKeyOff
#define SsUtSetReverbDepth Psx_SsUtSetReverbDepth
#define SsUtSetReverbType Psx_SsUtSetReverbType
#define SsUtReverbOn Psx_SsUtReverbOn
#define SsSetMono Psx_SsSetMono
#define SsSetStereo Psx_SsSetStereo
#define SsVabClose Psx_SsVabClose
#define SsVabOpenHead Psx_SsVabOpenHead
#define SsVabTransBody Psx_SsVabTransBody
#define SsVabTransCompleted Psx_SsVabTransCompleted

/* LIBPRESS: the movie decoder. Its code is in JOB/DM.X, and the matching C has
 * it with the names Mdec_ (docs/sdk.md). The native build does not compile that
 * C. These are the functions that the game calls, with their PsyQ names. */
#define Mdec_Init Psx_DecDCTReset
#define Mdec_StartDecode Psx_DecDCTin
#define Mdec_ReceiveImage Psx_DecDCTout
#define Mdec_SetOutCallback Psx_DecDCToutCallback
#define Mdec_DecodeVlc Psx_DecDCTvlc

#endif
