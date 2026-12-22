#ifndef OVERLAY_FUNCS_H
#define OVERLAY_FUNCS_H
/*
 * The functions that the tables of data.c point to. Only data.c includes this
 * file: an overlay file cannot declare a function of another overlay.
 *
 * The overlay functions need the mark IN_IMAGE, because all overlays load at
 * one address. The linker of the exe takes their addresses from
 * config/overlay_funcs.symbol_addrs.<version>.txt, which only the exe config
 * lists (docs/native-data.md, "An exe table that points to an overlay").
 */

#include "disc_types.h"

/* The modes and their steps. */
void Mode_Start(void);
void Mode_InitSound(void);
void Mode_Unused(void);
void DmMode_Run(void);
void DmMode_LoadBattle(void);
void DmMode_RunBattle(void);
void StoryMode_Run(void);
void StoryMode_LoadFirstBattle(void);
void StoryMode_RunFirstBattle(void);
void StoryMode_EnterTown(void);
void StoryMode_LoadBattle(void);
void StoryMode_RunBattle(void);
void VmMode_Run(void);
void VmMode_Start(void);
void VmMode_LoadBattle(void);
void VmMode_RunBattle(void);
void CmMode_Run(void);
void CmMode_Start(void);
void CmMode_LoadBattle(void);
void CmMode_RunBattle(void);
void TmMode_Run(void);

/* The loaders of the overlays. */
void Load_Dm(void);
void Load_O1(void);
void Load_Sm(void);
void Load_Vm(void);
void Load_Cm(void);
void Load_Tm(void);

/* The pages of the option menu. */
void OptMenu_Main(void);
void OptMenu_Surrender(void);
void OptMenu_BattleConfig(void);
#ifndef VERSION_JP
void OptMenu_KeyPickPlayer(void);
void OptMenu_KeyConfig(void);
#endif
void OptMenu_SoundConfig(void);

/* JOB/DM.X */
void Title_Load(void) IN_IMAGE(dm);
void Prologue_Run(void) IN_IMAGE(dm);
void Demo_SetupBattle(void) IN_IMAGE(dm);
void Title_Run(void) IN_IMAGE(dm);
void Title_Menu(void) IN_IMAGE(dm);
void LoadGame_Run(void) IN_IMAGE(dm);
void NewGame_CheckCard(void) IN_IMAGE(dm);
void Title_Options(void) IN_IMAGE(dm);
void Debug_ViewModels(void) IN_IMAGE(dm);
void Debug_ViewDragons(void) IN_IMAGE(dm);
void Movie_PlayLogo(void) IN_IMAGE(dm);
void Story_SelectStart(void) IN_IMAGE(dm);
void NewGame_RunScenes(void) IN_IMAGE(dm);

/* JOB/O1.X, JOB/SM.X, JOB/VM.X, JOB/CM.X and JOB/TM.X */
void Story_RunAfterBattle(void) IN_IMAGE(o1);
void Sm_Main(void) IN_IMAGE(sm);
void Duel_Run(void) IN_IMAGE(vm);
void Team_Run(void) IN_IMAGE(cm);
void Trade_Run(void) IN_IMAGE(tm);

#endif
