#ifndef WINDOW_H
#define WINDOW_H
/*
 * The window of the player: the picture, the sound, the keyboard and the controllers of the host.
 * It is the only part of the program that uses SDL and the time of the host.
 *
 * The keys of port 1: the arrows, Z (cross), X (circle), A (square), S (triangle),
 * Q (L1), W (R1), 1 (L2), 2 (R2), Enter (start), Backspace (select).
 * F11 changes between the window and the full screen.
 */

/*
 * Open the window. With HAS_CONTROLLERS, the host gives the buttons: the keyboard and the
 * first controller are port 1, and the second controller is port 2. Without it, this part
 * does not change the ports, and an input file can give the buttons.
 * From here, Platform_Stop also shows its message in a dialog.
 */
void Window_Open(int hasControllers);

/*
 * One vertical blank: show the picture, wait for the time of the next one, and read the
 * buttons. Clock_SetHostFrame calls it. The program ends if the player closes the window.
 */
void Window_NextFrame(void);

#endif
