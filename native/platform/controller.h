#ifndef CONTROLLER_H
#define CONTROLLER_H
/*
 * The controllers: what is in the two ports, and how it answers the PS1.
 *
 * LIBPAD (libpad.c) has one exchange with each port in each vertical blank. This part
 * gives the answer that the hardware gives. The input file sets the buttons
 * (input_file.h), and a controller of the host can do the same later.
 */

typedef enum {
    CONTROLLER_NONE,
    CONTROLLER_DIGITAL,  /* 14 buttons, no motor (SCPH-1080) */
    CONTROLLER_DUALSHOCK /* two motors and commands for its settings (SCPH-1200). It is
                            in its digital mode: no model of its ANALOG button and sticks yet */
} ControllerType;

/* The buttons. The bit is the place in the answer of a controller. */
enum {
    BUTTON_SELECT = 0x0001,
    BUTTON_L3 = 0x0002,
    BUTTON_R3 = 0x0004,
    BUTTON_START = 0x0008,
    BUTTON_UP = 0x0010,
    BUTTON_RIGHT = 0x0020,
    BUTTON_DOWN = 0x0040,
    BUTTON_LEFT = 0x0080,
    BUTTON_L2 = 0x0100,
    BUTTON_R2 = 0x0200,
    BUTTON_L1 = 0x0400,
    BUTTON_R1 = 0x0800,
    BUTTON_TRIANGLE = 0x1000,
    BUTTON_CIRCLE = 0x2000,
    BUTTON_CROSS = 0x4000,
    BUTTON_SQUARE = 0x8000
};

#define CONTROLLER_PORTS 2
#define CONTROLLER_PARAMETERS 6
#define CONTROLLER_ANSWER 8

/* Put a controller in a port, or remove it (CONTROLLER_NONE). It starts with no button
   held and with its settings from the factory. */
void Controller_Connect(int port, ControllerType type);

/* Set the buttons that the player holds: the BUTTON_ bits. */
void Controller_SetButtons(int port, unsigned int buttons);

/* 1 if there is a controller and it has the command now. */
int Controller_Accepts(int port, unsigned int command);

/*
 * One exchange. The PS1 sends COMMAND and then the parameters. The controller reads only
 * as many parameters as its answer has room for. The result is the length of ANSWER: its
 * type, 0x5A, and its data. It is 0 if there is no controller, or if the controller does
 * not have the command.
 */
int Controller_Exchange(int port, unsigned int command, const unsigned char parameters[CONTROLLER_PARAMETERS],
                        unsigned char answer[CONTROLLER_ANSWER]);

/* The strength of the motors now: SMALL is 0 or 1, and LARGE is 0 to 255. */
void Controller_GetMotors(int port, int *small, int *large);

#endif
