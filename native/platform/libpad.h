#ifndef LIBPAD_H
#define LIBPAD_H
/*
 * The state of a port in LIBPAD. Only libpad.c changes it. The test compares it with a
 * record of the emulator. The comments give the place in the structure of the library.
 */
#include "controller.h"
#include "psyq.h"

typedef struct PadPort PadPort;

struct PadPort {
    int state;            /* 0x49: the result of PadGetState when no command is active */
    int step;             /* 0x46: the step of the job, or one of the STEP_ numbers */
    int index;            /* 0x47 */
    int type;             /* 0xE8: the type of the controller, for example 4 */
    int exId;             /* 0xE6: the type with functions, or 0 */
    int command;          /* 0x36: the command that is active, or 0 for a read */
    int lastCommand;      /* 0x37 */
    int failures;         /* 0x4A: in a row */
    int allFailures;      /* 0x4C */
    void (*send)(PadPort *port);    /* 0x14: the job, or null for the first part */
    int (*receive)(PadPort *port);  /* 0x18 */
    const u8 *motors;     /* 0x28: PadSetAct */
    int motorCount;       /* 0x34 */
    const u8 *newAlign;   /* 0x20: PadSetActAlign */
    u8 parameters[CONTROLLER_PARAMETERS]; /* 0x2C and 0x35 */
    u8 hasPower[CONTROLLER_PARAMETERS];   /* 0x57: the motor bytes that the port sends */
    u8 align[CONTROLLER_PARAMETERS];      /* 0x5D: the motor of each byte */
    int modeCount;        /* 0xE3 */
    int mode;             /* 0xE4 */
    int motorKinds;       /* 0xE9 */
    int setCount;         /* 0xEA */
    int infoSize;         /* 0xEC */
    int setLeft;          /* 0x48 */
    int hasInfo;          /* 0x04 is not null */
    u16 modes[64];        /* 0x00 */
    u8 motorInfo[26][5];  /* 0x04 */
    u8 *buffer;           /* 0x30: the buffer of the game */
    u8 answer[CONTROLLER_ANSWER]; /* 0x3C */
    int answerLength;     /* 0x44 */
    int waits;            /* the answer waits for the library to read it */
};

const PadPort *Pad_Port(int port);

/* The game calls PadGetState for port 0 one time in each pass of its main loop. LIBPAD
   calls FUNCTION first then. The input file counts the passes with it. Null removes it. */
void Pad_SetPassFunction(void (*function)(void));

#endif
