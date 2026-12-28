/* The threads that draw the bands of the fine picture (gpu.h). */
#ifndef WORKERS_H
#define WORKERS_H

/* Start the threads. Call it on the thread of the game, one time, before Workers_Run. */
void Workers_Start(void);

/*
 * Call WORK one time for each number below COUNT, on some threads at the same time, and wait for all of them. The
 * thread that calls it works too. Only one thread can call this function. It is a GpuRunner (gpu.h).
 */
void Workers_Run(void (*work)(int number), int count);

/* The time of all calls of Workers_Run, in nanoseconds. */
unsigned long long Workers_Time(void);

#endif
