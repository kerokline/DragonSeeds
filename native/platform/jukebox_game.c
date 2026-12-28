/*
 * The part of the jukebox that uses the objects of the game (jukebox.h). The build compiles it one time
 * for each disc, with the names of the main program.
 */
#include "common.h"
#include "exe.h"
#include "jukebox.h"

void Mode_InitSound(void);
void Snd_LoadBgm(s32 idx);
void Snd_PlayBgm(s16 arg0);
s32 Snd_PlayXa(s32 arg);
void Snd_StopAllVoices(void);
void Snd_StopXa(void);
void Snd_Unload(s32 mask);
s32 Snd_UpdateXa(void);

#define SONG_SLOT 3
#define SONG_MASK 4 /* the slot 3 for Snd_Unload */

static void Start(void)
{
    gMode.w = 0x10001; /* the first pass of mode 1, which also selects the reverb */
    Mode_InitSound();
}

static void Stop(void)
{
    Snd_StopXa();
    Snd_Unload(SONG_MASK);
    Snd_StopAllVoices();
}

static void PlaySong(int number)
{
    Snd_LoadBgm(number);
    Snd_PlayBgm(gSeqIds[SONG_SLOT]);
}

static void PlayStream(int number)
{
    Snd_PlayXa(number);
}

static int GoesOn(int isStream)
{
    if (isStream) {
        return Snd_UpdateXa() == 0;
    }
    return gSeqOpen[SONG_SLOT] != 0; /* a reset of the game closes it */
}

#define FUNCTIONS { Start, PlaySong, PlayStream, Stop, GoesOn }
#ifdef VERSION_JP
const JukeboxGame jp_gJukebox = FUNCTIONS;
#else
const JukeboxGame us_gJukebox = FUNCTIONS;
#endif
