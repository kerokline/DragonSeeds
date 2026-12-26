#ifndef INPUT_FILE_H
#define INPUT_FILE_H
/*
 * The input file: the buttons that a run of the program gets.
 *
 * The file is text. "#" starts a comment. First it has a line for each controller:
 *
 *   port 1 digital          or dualshock. A port with no line has no controller.
 *
 * Then it has a line for each change:
 *
 *   PASS BUTTONS            from this pass, the player holds these buttons in port 1
 *   PASS BUTTONS BUTTONS    the same for port 1 and port 2
 *   PASS card1 out          the player removes the card of slot 1. The buttons do not change
 *   PASS card1 in           the player puts the same card back. card2 is slot 2
 *   PASS end                the end of the run
 *
 * BUTTONS is a list with "+", for example cross+up. "-" is no button, and "out" removes the
 * controller. The names are: select l3 r3 start up right down left l2 r2 l1 r1 triangle
 * circle cross square.
 *
 * PASS is a pass of the main loop of the game, and the first one is 1. The program and the
 * PS1 do not need the same time to load, but they make the same passes. So a file gives the
 * same run in the emulator (tools/native/input_file.lua).
 */

/* Read the file. A line that is not correct stops the program. */
void Input_Open(const char *path);

/* The next pass starts. Pad_SetPassFunction calls it. */
void Input_NextPass(void);

/* 1 after the pass of the "end" line. */
int Input_HasEnded(void);

#endif
