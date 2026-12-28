/*
 * The threads that draw the bands of the fine picture (native/platform/workers.h).
 *
 * They stop with the program. Each thread takes the next number until there
 * are no more. So a band with many pixels does not hold the others.
 */
#include <stddef.h>

#include <SDL3/SDL.h>

#include "platform.h"
#include "workers.h"

#define THREADS_MAX 15 /* and the thread that calls Workers_Run */

static SDL_Semaphore *sStart, *sDone;
static int sThreads;
static void (*sWork)(int number);
static int sCount;
static SDL_AtomicInt sNext;
static unsigned long long sTime;

static void TakeNumbers(void)
{
    int number;

    while ((number = SDL_AddAtomicInt(&sNext, 1)) < sCount) {
        sWork(number);
    }
}

static int SDLCALL RunThread(void *data)
{
    (void)data;
    for (;;) {
        SDL_WaitSemaphore(sStart);
        TakeNumbers();
        SDL_SignalSemaphore(sDone);
    }
    return 0; /* not reached: some compilers want it */
}

void Workers_Start(void)
{
    int most = SDL_GetNumLogicalCPUCores() - 2, i; /* the game and the caller have their own */

    sStart = SDL_CreateSemaphore(0);
    sDone = SDL_CreateSemaphore(0);
    if (sStart == NULL || sDone == NULL) {
        Platform_Stop("The program cannot start its threads: %s.", SDL_GetError());
    }
    for (i = 0; i < THREADS_MAX && i < most; i++) {
        SDL_Thread *thread = SDL_CreateThread(RunThread, "Picture", NULL);

        /* With less threads, the result is the same. */
        if (thread != NULL) {
            SDL_DetachThread(thread);
            sThreads++;
        }
    }
}

void Workers_Run(void (*work)(int number), int count)
{
    Uint64 start = SDL_GetTicksNS();
    int i;

    sWork = work;
    sCount = count;
    SDL_SetAtomicInt(&sNext, 0);
    for (i = 0; i < sThreads; i++) {
        SDL_SignalSemaphore(sStart);
    }
    TakeNumbers();
    for (i = 0; i < sThreads; i++) {
        SDL_WaitSemaphore(sDone);
    }
    sTime += SDL_GetTicksNS() - start;
}

unsigned long long Workers_Time(void)
{
    return sTime;
}
