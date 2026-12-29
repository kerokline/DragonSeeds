/* The refreshes of the screen (refresh.h). */
#include "refresh.h"

#ifdef _WIN32

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

/* The functions of gdi32.dll for a refresh, from the documentation of Microsoft (d3dkmthk.h). The compiler has no header for them. */
typedef struct {
    HDC dc;
    UINT adapter;
    LUID id;
    UINT source;
} OpenAdapter;

typedef struct {
    UINT adapter, device, source;
} WaitRefresh;

typedef struct {
    UINT adapter;
} CloseAdapter;

typedef LONG(WINAPI *OpenFunction)(OpenAdapter *);
typedef LONG(WINAPI *WaitFunction)(const WaitRefresh *);
typedef LONG(WINAPI *CloseFunction)(const CloseAdapter *);

/* A thread can start late after a refresh. So the clock takes only a part of each distance. */
#define CLOCK_CORRECTS 0.1
#define TIME_CORRECTS 0.002
/* A larger distance (a part of the time between two refreshes) is a late start of the thread. After this number of them, one
   after the other, the clock itself is wrong, and it starts again. */
#define MOST_DISTANCE 0.1
#define MOST_WRONG 8
/* With no refresh in this time, the screen is off. */
#define SCREEN_OFF_NANOSECONDS 200000000.0

static OpenFunction sOpen;
static WaitFunction sWait;
static CloseFunction sClose;
static WaitRefresh sScreen;
static SDL_Thread *sThread;
static SDL_AtomicInt sStops;
static SDL_Mutex *sLock;
/* With the lock: */
static Refresh sRefresh;
static bool sHasRefresh;
static double sHeard; /* the time of the last refresh that came */

static void Hear(double now)
{
    static int wrong;
    double count, distance;

    SDL_LockMutex(sLock);
    sHeard = now;
    count = SDL_floor((now - sRefresh.at) / sRefresh.time + 0.5);
    distance = now - sRefresh.at - count * sRefresh.time;
    if (!sHasRefresh || wrong >= MOST_WRONG) {
        sRefresh.at = now;
        sRefresh.number += sHasRefresh && count >= 1 ? (unsigned long long)count : 1;
        sHasRefresh = true;
        wrong = 0;
    } else if (SDL_fabs(distance) > MOST_DISTANCE * sRefresh.time) {
        wrong++;
    } else if (count >= 1) {
        sRefresh.at += count * sRefresh.time + distance * CLOCK_CORRECTS;
        sRefresh.number += (unsigned long long)count;
        sRefresh.time += distance / count * TIME_CORRECTS;
        wrong = 0;
    }
    SDL_UnlockMutex(sLock);
}

static int SDLCALL Listen(void *data)
{
    (void)data;
    SDL_SetCurrentThreadPriority(SDL_THREAD_PRIORITY_TIME_CRITICAL);
    while (SDL_GetAtomicInt(&sStops) == 0) {
        if (sWait(&sScreen) == 0) {
            Hear((double)SDL_GetTicksNS());
        } else {
            SDL_Delay(20); /* the screen is off, or it changes its mode */
        }
    }
    return 0;
}

static void Stop(void)
{
    const CloseAdapter adapter = { sScreen.adapter };

    if (sThread != NULL) {
        SDL_SetAtomicInt(&sStops, 1);
        SDL_WaitThread(sThread, NULL);
        SDL_SetAtomicInt(&sStops, 0);
        sThread = NULL;
        sClose(&adapter);
    }
    sHasRefresh = false;
}

static bool OpenScreen(SDL_Window *window)
{
    HWND handle = SDL_GetPointerProperty(SDL_GetWindowProperties(window), SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);
    OpenAdapter open = { 0 };
    MONITORINFOEXA monitor;
    LONG result;

    if (handle == NULL) { /* a window of a test, with no screen */
        return false;
    }
    monitor.cbSize = sizeof(monitor);
    if (!GetMonitorInfoA(MonitorFromWindow(handle, MONITOR_DEFAULTTONEAREST), (MONITORINFO *)&monitor)) {
        return false;
    }
    open.dc = CreateDCA(NULL, monitor.szDevice, NULL, NULL);
    if (open.dc == NULL) {
        return false;
    }
    result = sOpen(&open);
    DeleteDC(open.dc);
    sScreen.adapter = open.adapter;
    sScreen.source = open.source;
    return result == 0;
}

bool Refresh_Follow(SDL_Window *window, double rate)
{
    if (sLock == NULL) {
        SDL_SharedObject *library = SDL_LoadObject("gdi32.dll");

        sLock = SDL_CreateMutex();
        if (library != NULL) {
            sOpen = (OpenFunction)SDL_LoadFunction(library, "D3DKMTOpenAdapterFromHdc");
            sWait = (WaitFunction)SDL_LoadFunction(library, "D3DKMTWaitForVerticalBlankEvent");
            sClose = (CloseFunction)SDL_LoadFunction(library, "D3DKMTCloseAdapter");
        }
    }
    Stop();
    if (sLock == NULL || sOpen == NULL || sWait == NULL || sClose == NULL || rate <= 0 || !OpenScreen(window)) {
        return false;
    }
    sRefresh.time = 1e9 / rate;
    sThread = SDL_CreateThread(Listen, "refresh", NULL);
    if (sThread == NULL) {
        const CloseAdapter adapter = { sScreen.adapter };

        sClose(&adapter);
    }
    return sThread != NULL;
}

bool Refresh_Read(Refresh *refresh)
{
    bool isGood;

    if (sThread == NULL) {
        return false;
    }
    SDL_LockMutex(sLock);
    *refresh = sRefresh;
    isGood = sHasRefresh && (double)SDL_GetTicksNS() - sHeard < SCREEN_OFF_NANOSECONDS;
    SDL_UnlockMutex(sLock);
    return isGood;
}

#else

bool Refresh_Follow(SDL_Window *window, double rate)
{
    (void)window;
    (void)rate;
    return false;
}

bool Refresh_Read(Refresh *refresh)
{
    (void)refresh;
    return false;
}

#endif
