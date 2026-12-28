/*
 * The work of the renderer (picture_jobs.h).
 *
 * A record belongs to all that count it in USERS: the game, the job that waits, and the job that the renderer
 * does. A new job takes the place of the one that waits. So at most five records have a user: the two of the job
 * that the renderer does, the two of the job that waits, and the one that the game fills.
 */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL.h>

#include "picture_jobs.h"
#include "renderer.h"
#include "workers.h"

#define RECORDS 5
#define MOST_MESSAGE 1024

typedef struct {
    const FrameRecord *before, *now; /* null for no job */
    int count, hasWhole;
    unsigned int step;
} Job;

static FrameRecord *sRecords[RECORDS];
static int sUsers[RECORDS];

static int sHasThread;
static SDL_ThreadID sThread;
static SDL_Mutex *sLock;      /* for all objects below, and for sUsers */
static SDL_Condition *sChange;
static Job sWaits, sRuns;
static unsigned int sStep = 1; /* the number of the pictures of the game */
static int sReady;             /* the pictures between two others of this step */
static unsigned int sWholeStep[2]; /* the step that made each whole picture, or 0 */
static int sHasStopped;
static char sMessage[MOST_MESSAGE];

/* The game reads a picture only if it is ready, and the renderer writes it only before that. */
static DisplayPicture sPictures[JOB_PICTURES_MAX];
/* The whole picture of a step with an even number, and of one with an odd number. */
static DisplayPicture sWhole[2];

/* ---- The lock ---- */

static void Leave(void)
{
    if (sHasThread) {
        SDL_UnlockMutex(sLock);
    }
}

/* The thread of the game stops the program for the renderer, because the window can show the message only there. */
static void Enter(void)
{
    if (!sHasThread) {
        return;
    }
    SDL_LockMutex(sLock);
    if (sHasStopped && SDL_GetCurrentThreadID() != sThread) {
        SDL_UnlockMutex(sLock);
        Platform_Stop("%s", sMessage);
    }
}

void Renderer_Stop(const char *format, ...)
{
    char message[MOST_MESSAGE];
    va_list args;

    va_start(args, format);
    vsnprintf(message, sizeof(message), format, args);
    va_end(args);
    if (!sHasThread) {
        Platform_Stop("%s", message);
    }
    SDL_LockMutex(sLock);
    memcpy(sMessage, message, sizeof(sMessage));
    sHasStopped = 1;
    SDL_BroadcastCondition(sChange);
    SDL_UnlockMutex(sLock);
    for (;;) {
        SDL_Delay(1000);
    }
}

/* ---- The records ---- */

static int NumberOf(const FrameRecord *record)
{
    int i;

    for (i = 0; i < RECORDS; i++) {
        if (sRecords[i] == record) {
            return i;
        }
    }
    Platform_Stop("The program gave the renderer a record that it does not know.");
}

static void EndJob(Job *job)
{
    if (job->now != NULL) {
        sUsers[NumberOf(job->before)]--;
        sUsers[NumberOf(job->now)]--;
        job->before = job->now = NULL;
    }
}

FrameRecord *Jobs_NewRecord(void)
{
    int i;

    Enter();
    for (i = 0; i < RECORDS; i++) {
        if (sUsers[i] == 0) {
            sUsers[i] = 1;
            sRecords[i]->isGood = 0;
            Leave();
            return sRecords[i];
        }
    }
    Leave();
    Platform_Stop("The renderer has no free record.");
}

void Jobs_Release(FrameRecord *record)
{
    Enter();
    sUsers[NumberOf(record)]--;
    Leave();
}

/* ---- The jobs ---- */

/* The steps after the one that made sRuns. */
static unsigned int Age(void)
{
    unsigned int age;

    Enter();
    age = sStep - sRuns.step;
    Leave();
    return age;
}

static FILE *sLog;

void Jobs_SetLog(const char *path)
{
    sLog = fopen(path, "w");
    if (sLog == NULL) {
        Platform_Stop("The program cannot write the file %s.", path);
    }
    fputs("record,scene,cleared,part,width,height,ms,threads_ms\n", sLog);
}

static int sScale; /* of the memory for a fine picture */
static const GpuFineDrawer *sDrawer;

static int Draw(double part, DisplayPicture *picture)
{
    static unsigned int number;
    Uint64 start = SDL_GetTicksNS(), threads = Workers_Time();
    int isGood;

    /* A picture of the drawer has no pixels here. It needs them after an error of the drawer. */
    if (sScale > 1 && picture->fine == NULL && (sDrawer == NULL || !sDrawer->isReady())) {
        Display_MakeFine(picture, sScale);
    }
    isGood = Renderer_Draw(sRuns.before, sRuns.now, part, picture);
    picture->number = isGood ? ++number : 0;
    if (sLog != NULL && isGood) {
        fprintf(sLog, "%u,%d,%d,%.3f,%d,%d,%.3f,%.3f\n", sRuns.now->number, sRuns.now->isScene, sRuns.now->isCleared, part,
                picture->width, picture->height, (double)(SDL_GetTicksNS() - start) / 1e6,
                (double)(Workers_Time() - threads) / 1e6);
        fflush(sLog);
    }
    return isGood;
}

/* Draw the pictures of sRuns. An old picture is not for the screen. */
static void RunJob(void)
{
    int i;

    for (i = 0; i < sRuns.count && Age() == 0; i++) {
        if (!Draw((i + 1.0) / (sRuns.count + 1), &sPictures[i])) {
            break;
        }
        Enter();
        if (sStep == sRuns.step) {
            sReady = i + 1;
        }
        Leave();
    }
    if (sRuns.hasWhole && Age() <= 1 && Draw(1, &sWhole[sRuns.step & 1])) {
        Enter();
        sWholeStep[sRuns.step & 1] = sRuns.step;
        Leave();
    }
}

static int SDLCALL RunThread(void *data)
{
    (void)data;
    SDL_LockMutex(sLock);
    for (;;) {
        while (sWaits.now == NULL) {
            SDL_WaitCondition(sChange, sLock);
        }
        sRuns = sWaits;
        sWaits.before = sWaits.now = NULL;
        SDL_UnlockMutex(sLock);
        RunJob();
        SDL_LockMutex(sLock);
        EndJob(&sRuns);
        SDL_BroadcastCondition(sChange);
    }
    return 0; /* not reached: some compilers want it */
}

void Jobs_Start(int hasThread, int scale, const GpuFineDrawer *drawer)
{
    SDL_Thread *thread;
    int i;

    for (i = 0; i < RECORDS; i++) {
        sRecords[i] = calloc(1, sizeof(*sRecords[i]));
        if (sRecords[i] == NULL) {
            Platform_Stop("There is not sufficient memory for the smooth battles.");
        }
    }
    sScale = scale;
    sDrawer = drawer;
    Workers_Start();
    Renderer_SetRunner(Workers_Run);
    Renderer_SetDrawer(drawer);
    if (!hasThread) {
        return;
    }
    sLock = SDL_CreateMutex();
    sChange = SDL_CreateCondition();
    if (sLock == NULL || sChange == NULL) {
        Platform_Stop("The program cannot make the thread of the renderer: %s.", SDL_GetError());
    }
    sHasThread = 1;
    SDL_LockMutex(sLock);
    thread = SDL_CreateThread(RunThread, "Renderer", NULL);
    if (thread == NULL) {
        Platform_Stop("The program cannot make the thread of the renderer: %s.", SDL_GetError());
    }
    sThread = SDL_GetThreadID(thread);
    SDL_DetachThread(thread);
    SDL_UnlockMutex(sLock);
}

void Jobs_NextStep(void)
{
    Enter();
    EndJob(&sWaits);
    sStep++;
    sReady = 0;
    Leave();
}

void Jobs_Draw(const FrameRecord *before, const FrameRecord *now, int count, int hasWhole)
{
    Enter();
    sUsers[NumberOf(before)]++;
    sUsers[NumberOf(now)]++;
    sWaits = (Job){ before, now, count, hasWhole, sStep };
    if (sHasThread) {
        SDL_BroadcastCondition(sChange);
        Leave();
        return;
    }
    sRuns = sWaits;
    sWaits.before = sWaits.now = NULL;
    RunJob();
    EndJob(&sRuns);
}

int Jobs_ReadyCount(void)
{
    int ready;

    Enter();
    ready = sReady;
    Leave();
    return ready;
}

void Jobs_Wait(void)
{
    if (!sHasThread) {
        return;
    }
    Enter();
    while (!sHasStopped && (sWaits.now != NULL || sRuns.now != NULL)) {
        SDL_WaitCondition(sChange, sLock);
    }
    Leave();
    Enter(); /* it stops the program if the renderer did */
    Leave();
}

const DisplayPicture *Jobs_Picture(int number)
{
    return &sPictures[number];
}

const DisplayPicture *Jobs_WholePicture(void)
{
    unsigned int step;
    int isReady;

    Enter();
    step = sStep - 1;
    isReady = sWholeStep[step & 1] == step;
    Leave();
    return isReady ? &sWhole[step & 1] : NULL;
}
