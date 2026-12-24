/*
 * A model of the controllers.
 *
 * The answers of the DualShock agree with a run of PCSX-Redux, and with its source and the
 * psx-spx document. They were not measured on a real controller.
 */
#include <string.h>

#include "controller.h"
#include "platform.h"

#define DUALSHOCK_MODES 2
#define DUALSHOCK_MOTORS 2
#define NO_MOTOR 0xFF

#define TYPE_DIGITAL 0x41
#define TYPE_SETTINGS 0xF3 /* the answer in the settings mode of a DualShock */
#define ANSWER_MARK 0x5A

#define COMMAND_READ 0x42
#define COMMAND_SETTINGS 0x43

typedef struct {
    ControllerType type;
    unsigned int buttons;
    int inSettings;
    int hasMotorMap; /* the PS1 used the settings mode, so the old way to start a motor is off */
    unsigned char motorMap[CONTROLLER_PARAMETERS]; /* the motor of each parameter of a read */
    int small, large;
} Controller;

static Controller sControllers[CONTROLLER_PORTS];

static Controller *At(int port)
{
    if (port < 0 || port >= CONTROLLER_PORTS) {
        Platform_Stop("The controller port %d is not correct.", port);
    }
    return &sControllers[port];
}

void Controller_Connect(int port, ControllerType type)
{
    Controller *controller = At(port);

    memset(controller, 0, sizeof(*controller));
    memset(controller->motorMap, NO_MOTOR, sizeof(controller->motorMap));
    controller->type = type;
}

void Controller_SetButtons(int port, unsigned int buttons)
{
    At(port)->buttons = buttons;
}

void Controller_GetMotors(int port, int *small, int *large)
{
    *small = At(port)->small;
    *large = At(port)->large;
}

/* The answer to a read. A button that the player holds is 0. */
static int ReadButtons(const Controller *controller, unsigned char *answer)
{
    answer[0] = TYPE_DIGITAL;
    answer[2] = (unsigned char)~controller->buttons;
    answer[3] = (unsigned char)(~controller->buttons >> 8);
    if (!controller->inSettings) {
        return 4;
    }
    /* In the settings mode the answer also has the four numbers of the sticks. */
    answer[0] = TYPE_SETTINGS;
    memset(&answer[4], 0x80, 4);
    return CONTROLLER_ANSWER;
}

static void SetMotors(Controller *controller, const unsigned char *parameters, int count)
{
    int i;

    if (!controller->hasMotorMap) {
        /* The way of the first controllers with one motor. */
        controller->small = (parameters[0] & 0xC0) == 0x40 && (parameters[1] & 1);
        return;
    }
    for (i = 0; i < count; i++) {
        if (controller->motorMap[i] == 0) {
            controller->small = parameters[i] & 1;
        } else if (controller->motorMap[i] == 1) {
            controller->large = parameters[i];
        }
    }
}

/* A command of the settings mode. PARAMETER is the first one. */
static int Settings(Controller *controller, unsigned int command, const unsigned char *parameters,
                    unsigned char *answer)
{
    /* For each motor: a function, a kind, a size and the power that it needs. */
    static const unsigned char motors[DUALSHOCK_MOTORS][4] = { { 1, 2, 0, 10 }, { 1, 1, 1, 20 } };
    /* The two motors can run at the same time. */
    static const unsigned char together[4] = { 2, 0, 1, 0 };
    /* The number of each mode when it has functions: digital and analog. */
    static const unsigned char modes[DUALSHOCK_MODES] = { 4, 7 };
    unsigned char parameter = parameters[0];

    answer[0] = TYPE_SETTINGS;
    memset(&answer[2], 0, 6);
    switch (command) {
    case COMMAND_SETTINGS: /* go into the settings mode, or out of it */
        controller->inSettings = parameter == 1;
        break;
    case 0x45: /* what the controller has */
        answer[2] = 1;
        answer[3] = DUALSHOCK_MODES;
        answer[4] = 0; /* the mode now: digital */
        answer[5] = DUALSHOCK_MOTORS;
        answer[6] = 1; /* one set of motors that run together */
        break;
    case 0x46:
        if (parameter < DUALSHOCK_MOTORS) {
            memcpy(&answer[4], motors[parameter], 4);
        }
        break;
    case 0x47:
        if (parameter == 0) {
            memcpy(&answer[4], together, 4);
        }
        break;
    case 0x4C:
        if (parameter < DUALSHOCK_MODES) {
            answer[5] = modes[parameter];
        }
        break;
    case 0x4D: /* the motor of each parameter. The answer has the old map. */
        memcpy(&answer[2], controller->motorMap, CONTROLLER_PARAMETERS);
        memcpy(controller->motorMap, parameters, CONTROLLER_PARAMETERS);
        break;
    default:
        Platform_Stop("The game sent the command 0x%02X to the controller. "
                      "The native build does not have this command yet.", command);
    }
    return CONTROLLER_ANSWER;
}

int Controller_Accepts(int port, unsigned int command)
{
    const Controller *controller = At(port);

    if (controller->type == CONTROLLER_NONE) {
        return 0;
    }
    if (command == COMMAND_READ) {
        return 1;
    }
    /* Out of the settings mode, a DualShock has only the command that goes into it. */
    return controller->type == CONTROLLER_DUALSHOCK && (controller->inSettings || command == COMMAND_SETTINGS);
}

int Controller_Exchange(int port, unsigned int command, const unsigned char parameters[CONTROLLER_PARAMETERS],
                        unsigned char answer[CONTROLLER_ANSWER])
{
    Controller *controller = At(port);
    int length;

    if (!Controller_Accepts(port, command)) {
        return 0;
    }
    answer[1] = ANSWER_MARK;
    if (command != COMMAND_READ && controller->inSettings) {
        return Settings(controller, command, parameters, answer);
    }
    length = ReadButtons(controller, answer);
    if (command == COMMAND_READ && controller->type == CONTROLLER_DUALSHOCK) {
        SetMotors(controller, parameters, length - 2);
    } else if (command == COMMAND_SETTINGS && parameters[0] == 1) {
        controller->inSettings = 1;
        controller->hasMotorMap = 1;
    }
    return length;
}
