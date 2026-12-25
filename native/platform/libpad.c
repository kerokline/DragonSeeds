/*
 * LIBPAD: the pads.
 *
 * The behavior was read from the library code of the two discs (PADENTRY, PADMAIN, PADIF,
 * PADPORTD, PADSEQD and PADCMD). The first three and PADCMD work with the registers of the
 * serial port. Here controller.c gives the answer of the controller.
 *
 * In each vertical blank, the library sends one command to each port. Usually it reads the
 * buttons. When a new controller answers, the library asks what the controller has, one
 * command for each vertical blank. The library reads an answer later than it gets it: while
 * the other port answers, or in the next vertical blank if the other port has no controller.
 */
#include <stddef.h>
#include <string.h>

#include "disc_version.h"
#include "interrupts.h"
#include "libpad.h"

int Psx_EnterCriticalSection(void);
void Psx_ExitCriticalSection(void);

void Psx_PadInitDirect(u8 *port0, u8 *port1);
void Psx_PadStartCom(void);
int Psx_PadGetState(int port);
int Psx_PadInfoMode(int port, int term, int offset);
void Psx_PadSetAct(int port, u8 *data, int length);
int Psx_PadSetActAlign(int port, const u8 *data);

/* The first byte of a buffer of the game. */
#define PORT_ANSWERS 0x00
#define PORT_NO_ANSWER 0xFF

/* The results of PadGetState. */
#define STATE_NO_CONTROLLER 0 /* PadStateDiscon */
#define STATE_FIND 1          /* PadStateFindPad */
#define STATE_SIMPLE 2        /* PadStateFindCTP1: a controller with no settings */
#define STATE_ASK 4           /* PadStateReqInfo */
#define STATE_STABLE 6        /* PadStateStable */

/* The steps. 2 and more belong to a job. */
#define STEP_FIND 0
#define STEP_ENTER 1    /* go into the settings mode */
#define STEP_JOB 2
#define STEP_LEAVE 0xFE /* go out of the settings mode */
#define STEP_DONE 0xFF

#define COMMAND_READ 0x42
#define COMMAND_SETTINGS 0x43
#define COMMAND_ALIGN 0x4D
#define TYPE_IN_SETTINGS 0xF3
#define NO_MOTOR 0xFF
#define MOST_INFO 0x80  /* the bytes that the library has for the data of a controller */
#define MOST_POWER 60   /* the power for the motors of the two ports */
#define OLD_POWER 10

static PadPort sPorts[CONTROLLER_PORTS];
static int sPower; /* that the motors use in this vertical blank */
static void (*sPassFunction)(void);

void Pad_SetPassFunction(void (*function)(void))
{
    sPassFunction = function;
}

const PadPort *Pad_Port(int port)
{
    return &sPorts[port];
}

static PadPort *PortOf(int port)
{
    return &sPorts[(port & 0xF0) != 0];
}

/* Forget the controller. */
static void Reset(PadPort *port)
{
    if (port->state == STATE_NO_CONTROLLER) {
        return;
    }
    port->state = STATE_NO_CONTROLLER;
    port->step = STEP_FIND;
    port->exId = 0;
    port->send = NULL;
    port->receive = NULL;
    port->modeCount = 0;
    port->mode = 0;
    port->motorKinds = 0;
    port->setCount = 0;
    port->hasInfo = 0;
    memset(port->align, NO_MOTOR, sizeof(port->align));
}

/* 1 if the port cannot take a new job: it has one, or its controller has no settings. */
static int IsBusy(const PadPort *port)
{
    return port->exId == 0 || port->step != STEP_DONE;
}

/* COMMAND with at most one parameter. The others are 0. */
static void SetCommand(PadPort *port, int command, int parameter)
{
    port->command = command;
    memset(port->parameters, 0, sizeof(port->parameters));
    port->parameters[0] = (u8)parameter;
}

/* The job after the first part: the number of each mode, the motors, and the sets of motors
   that can run together. */
static void SendDetails(PadPort *port)
{
    if (port->step == 2) {
        SetCommand(port, 0x4C, port->index);
    } else if (port->step == 3) {
        SetCommand(port, 0x46, port->index);
    } else if (port->step == 4 && port->setLeft == 0) {
        SetCommand(port, 0x47, port->index);
    } else if (port->step == 4) {
        SetCommand(port, 0x4B, 0);
    }
}

static int ReceiveDetails(PadPort *port)
{
    const u8 *answer = port->answer;

    switch (port->step) {
    case 2:
        port->modes[port->index++] = (u16)(answer[4] << 8 | answer[5]);
        if (port->index < port->modeCount) {
            return 0;
        }
        port->index = 0;
        return 1;
    case 3: {
        u8 *info = port->motorInfo[port->index++];

        info[0] = answer[4];
        info[1] = answer[5] & 0x7F;
        info[2] = answer[6];
        info[3] = answer[7];
        info[4] = answer[5] >> 7;
        if (port->index < port->motorKinds) {
            return 0;
        }
        port->index = 0;
        port->setLeft = 0;
        return 1;
    }
    case 4: {
        /* The first answer of a set has 3 of its motors, and each other one has 6. Only
           PadInfoComb gives them to a game, and this game does not call it. */
        int room = 6;

        if (port->setLeft == 0) {
            port->setLeft = answer[4];
            room = 3;
        }
        port->setLeft = port->setLeft > room ? port->setLeft - room : 0;
        if (port->setLeft != 0) {
            return 0;
        }
        port->index++;
        if (port->index >= port->setCount) {
            port->state = STATE_STABLE;
            port->step = STEP_LEAVE;
        }
        return 0;
    }
    default:
        return 1;
    }
}

/* The first part: what the controller has, and how much data that is. */
static void SendQuestion(PadPort *port)
{
    if (port->step == 2) {
        SetCommand(port, 0x45, 0);
    } else if (port->step == 3) {
        SetCommand(port, 0x4C, port->mode);
    } else if (port->step == 4) {
        SetCommand(port, 0x47, port->index);
    }
}

static int ReceiveQuestion(PadPort *port)
{
    const u8 *answer = port->answer;
    int size;

    switch (port->step) {
    case 2:
        port->modeCount = answer[3];
        port->mode = answer[4];
        port->motorKinds = answer[5];
        port->setCount = answer[6];
        port->exId = 0;
        port->infoSize = 0;
        return 1;
    case 3:
        port->exId = answer[4] << 8 | answer[5];
        port->index = 0;
        return 1;
    case 4:
        port->infoSize += 8 + ((answer[4] + 3) & ~3);
        port->index++;
        if (port->index < port->setCount) {
            return 0;
        }
        size = (port->modeCount + 1) / 2 * 4 + ((port->motorKinds * 5 + 3) & ~3) + 4 + port->infoSize;
        if (size > MOST_INFO) {
            port->step = STEP_LEAVE;
            port->state = STATE_SIMPLE;
            return 0;
        }
        if (!port->hasInfo && port->exId != 0) {
            port->hasInfo = 1;
            port->state = STATE_ASK;
            port->send = SendDetails;
            port->receive = ReceiveDetails;
            port->index = 0;
        }
        port->step = STEP_JOB;
        return 0;
    default:
        return 1;
    }
}

/* The job of PadSetActAlign. */
static void SendAlign(PadPort *port)
{
    port->command = COMMAND_ALIGN;
    memcpy(port->parameters, port->newAlign, sizeof(port->parameters));
}

/* The bytes of a motor get its number. If the game gives a motor fewer bytes than the
   motor needs, these bytes get no motor. */
static int ReceiveAlign(PadPort *port)
{
    int motor, i;

    for (motor = 0; motor < port->motorKinds; motor++) {
        int size = port->motorInfo[motor][2] == 0 ? 1 : port->motorInfo[motor][2];
        int bytes = 0;

        for (i = 0; i < CONTROLLER_PARAMETERS; i++) {
            bytes += port->newAlign[i] == motor;
        }
        for (i = 0; i < CONTROLLER_PARAMETERS; i++) {
            if (port->newAlign[i] != motor) {
                continue;
            }
            if (bytes < size) {
                port->align[i] = NO_MOTOR;
                bytes--;
            } else {
                port->align[i] = (u8)motor;
            }
        }
    }
    port->step = STEP_LEAVE;
    return 0;
}

/* Select the next command. The command 0 is a read. */
static void Send(PadPort *port)
{
    /* The JP library clears the answer before this place, so it has no such check. */
    if (!Version_IsJp() && port->answer[0] == TYPE_IN_SETTINGS) {
        if (port->type == 0) {
            SetCommand(port, COMMAND_SETTINGS, 0);
            return;
        }
        if (port->state == STATE_SIMPLE) {
            Reset(port);
        }
    }
    switch (port->step) {
    case STEP_FIND:
    case STEP_DONE:
        break;
    case STEP_ENTER:
        SetCommand(port, COMMAND_SETTINGS, 1);
        break;
    case STEP_LEAVE:
        SetCommand(port, COMMAND_SETTINGS, 0);
        break;
    default:
        if (port->send != NULL) {
            port->send(port);
        } else {
            SendQuestion(port);
        }
        break;
    }
}

/* The end of a command: PadGetState sees it for one more vertical blank. */
static void EndCommand(PadPort *port)
{
    port->lastCommand = port->command;
    port->command = 0;
}

static void Receive(PadPort *port)
{
    int oldType = port->type;
    int inSettings = port->answer[0] == TYPE_IN_SETTINGS;

    if (!inSettings) {
        port->type = port->answer[0] >> 4;
        port->buffer[0] = PORT_ANSWERS;
        port->buffer[1] = port->answer[0];
        memcpy(&port->buffer[2], &port->answer[2], (size_t)port->answerLength - 2);
    }
    /* The player changed the mode of the controller. */
    if (!IsBusy(port) && port->lastCommand == 0 && port->failures == 0 && port->type != oldType) {
        Reset(port);
    }
    port->failures = 0;
    if (port->step >= STEP_JOB && port->step < STEP_LEAVE && !inSettings) {
        Reset(port);
    }
    if (port->step == STEP_DONE || (port->step != STEP_FIND && port->command == 0)) {
        return;
    }
    switch (port->step) {
    case STEP_FIND:
        if (Version_IsJp() && port->type == 0) {
            break;
        }
        port->state = STATE_FIND;
        port->step = STEP_ENTER;
        break;
    case STEP_ENTER:
        port->index = 0;
        port->step = STEP_JOB;
        break;
    case STEP_LEAVE:
        port->step = STEP_DONE;
        break;
    default:
        port->step += port->receive != NULL ? port->receive(port) : ReceiveQuestion(port);
        break;
    }
}

/* The port did not answer. */
static void Fail(PadPort *port)
{
    port->allFailures++;
    if (port->step == STEP_ENTER) {
        if (port->failures < 2) {
            port->failures++;
            return;
        }
        port->state = STATE_SIMPLE;
        port->step = STEP_DONE;
        return;
    }
    if (port->step != STEP_FIND) {
        if (port->failures < 4) {
            port->failures++;
            return;
        }
        Reset(port);
    }
    port->buffer[0] = PORT_NO_ANSWER;
    port->buffer[1] = 0;
    port->type = 0;
}

/* Find the motor bytes that the port can send. The motors of the two ports share the power. */
static void SharePower(PadPort *port)
{
    int motor, i;

    memset(port->hasPower, 0, sizeof(port->hasPower));
    if (port->exId != 0 && port->motors != NULL) {
        int count = port->motorCount < CONTROLLER_PARAMETERS ? port->motorCount : CONTROLLER_PARAMETERS;

        for (motor = 0; motor < port->motorKinds; motor++) {
            int mask = port->motorInfo[motor][2] == 0 ? 1 : 0xFF;
            int runs = 0;

            for (i = 0; i < count; i++) {
                runs |= port->align[i] == motor && (port->motors[i] & mask) != 0;
            }
            if (!runs || sPower + port->motorInfo[motor][3] > MOST_POWER) {
                continue;
            }
            sPower += port->motorInfo[motor][3];
            for (i = 0; i < count; i++) {
                if (port->align[i] == motor) {
                    port->hasPower[i] = 1;
                }
            }
        }
        return;
    }
    if (port->exId != 0) {
        port->hasPower[0] = port->type == 3;
        return;
    }
    if ((port->type == 4 || port->type == 5 || port->type == 7) && port->motorCount >= 2) {
        /* The way of the first controllers with one motor. */
        if ((port->motors[0] & 0xC0) == 0x40 && (port->motors[1] & 1) && sPower + OLD_POWER <= MOST_POWER) {
            port->hasPower[0] = 1;
            port->hasPower[1] = 1;
            sPower += OLD_POWER;
        }
    } else if (port->type == 3) {
        port->hasPower[0] = 1;
    } else {
        memset(port->hasPower, 1, sizeof(port->hasPower));
    }
}

/* One byte after the command. */
static u8 ParameterOf(const PadPort *port, int i)
{
    if (port->command != 0) {
        return port->parameters[i];
    }
    return port->hasPower[i] && i < port->motorCount ? port->motors[i] : 0;
}

static void ReadAnswer(PadPort *port)
{
    if (port->waits) {
        Receive(port);
        EndCommand(port);
        port->waits = 0;
    }
}

static void Exchange(int number)
{
    PadPort *port = &sPorts[number];
    u8 parameters[CONTROLLER_PARAMETERS];
    unsigned int command;
    int i;

    ReadAnswer(port);
    Send(port);
    port->answer[0] = 0;
    command = port->command != 0 ? (unsigned int)port->command : COMMAND_READ;
    /* The library sends the first byte before it shares the power again. */
    parameters[0] = ParameterOf(port, 0);
    port->answerLength = 0;
    if (Controller_Accepts(number, command)) {
        SharePower(port);
        for (i = 1; i < CONTROLLER_PARAMETERS; i++) {
            parameters[i] = ParameterOf(port, i);
        }
        port->answerLength = Controller_Exchange(number, command, parameters, port->answer);
    }
    if (port->answerLength == 0) {
        Fail(port);
        EndCommand(port);
        return;
    }
    ReadAnswer(&sPorts[!number]);
    port->waits = 1;
}

/* It runs before the VBlank callbacks. */
static void ReadPorts(void)
{
    int number;

    sPower = 0;
    for (number = 0; number < CONTROLLER_PORTS; number++) {
        Exchange(number);
    }
}

void Psx_PadInitDirect(u8 *port0, u8 *port1)
{
    int number;

    memset(sPorts, 0, sizeof(sPorts));
    sPorts[0].buffer = port0;
    sPorts[1].buffer = port1;
    for (number = 0; number < CONTROLLER_PORTS; number++) {
        sPorts[number].buffer[0] = PORT_NO_ANSWER;
        sPorts[number].buffer[1] = 0;
        memset(sPorts[number].align, NO_MOTOR, sizeof(sPorts[number].align));
    }
}

/* Read the ports in each vertical blank. The function turns the interrupts on. */
void Psx_PadStartCom(void)
{
    int number;

    Psx_EnterCriticalSection();
    Interrupt_SetBiosVBlankHandler(ReadPorts);
    Psx_ExitCriticalSection();
    for (number = 0; number < CONTROLLER_PORTS; number++) {
        Reset(&sPorts[number]);
    }
}

/* PORT is 0x00 or 0x10. */
int Psx_PadGetState(int port)
{
    const PadPort *from = PortOf(port);

    if (port == 0 && sPassFunction != NULL) {
        sPassFunction();
    }
    /* While a command is active, or with no controller, two results are different. */
    if (from->command != 0 || from->lastCommand != 0 || from->buffer[0] != PORT_ANSWERS) {
        if (from->state == STATE_SIMPLE) {
            return STATE_FIND;
        }
        if (from->state == STATE_STABLE) {
            return STATE_ASK;
        }
    }
    return from->state;
}

/* TERM: 1 the type of the controller, 2 its type with functions, 3 the number of its mode,
   4 the type of the mode OFFSET, or the number of modes if OFFSET is less than 0,
   100 the number of failures. */
int Psx_PadInfoMode(int port, int term, int offset)
{
    const PadPort *from = PortOf(port);

    switch (term) {
    case 1:
        return from->type;
    case 2:
        return from->exId;
    case 3:
        return from->mode;
    case 4:
        if (offset < 0) {
            return from->modeCount;
        }
        return offset < from->modeCount ? from->modes[offset] : 0;
    case 100:
        return from->allFailures;
    default:
        return 0;
    }
}

/* The library keeps DATA, and sends its bytes in each vertical blank. */
void Psx_PadSetAct(int port, u8 *data, int length)
{
    PortOf(port)->motors = data;
    PortOf(port)->motorCount = length & 0xFF;
}

/* The library keeps DATA: the number of the motor for each of 6 bytes. The result is 0 if
   the port cannot take the command now. */
int Psx_PadSetActAlign(int port, const u8 *data)
{
    PadPort *to = PortOf(port);

    if (IsBusy(to)) {
        return 0;
    }
    to->step = STEP_ENTER;
    to->send = SendAlign;
    to->receive = ReceiveAlign;
    to->newAlign = data;
    return 1;
}
