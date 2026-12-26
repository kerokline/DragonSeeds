#ifndef LAUNCHER_H
#define LAUNCHER_H
/*
 * The launcher: the window that the player sees first. It selects and checks the disc, sets the
 * controls and the screen, and starts the game. The program opens it when it has no option but --home.
 *
 * The launcher runs this same program again for its work: with --prepare to check the disc and make
 * the game data, and with --window for the game. So a stop of one of them does not end the
 * launcher, and it shows the message. After a normal end of the game, the launcher ends too.
 */

/*
 * HOME is the home folder (home.h). STEPS is null, or a file for a check: then there is no window on the
 * screen, and the lines of the file are the player. The result is the exit code of the program.
 *
 *     press NAME     use the widget with this name
 *     key NAME       press a key ("Down", "Return")
 *     pad LABEL      press a controller button ("Pad down", "L trigger")
 *     click X Y      click with the mouse at this place of the picture (320 by 240)
 *     pick PATH      the answer to the file dialog. With no path, the player closed it
 *     wait           wait until the program that the launcher started ends. It can end before this step
 *     see TEXT       the page must have this text
 *     not TEXT       the page must not have it
 *     focus NAME     this widget must be the selected one
 *     shot FILE      write the page to a PNG file
 *     print          print each text of the page
 *     end            the launcher must end here
 *
 * A step that is not possible, or not true, ends the program with the exit code 1. The game of a
 * check has no window, and it ends after some frames.
 */
int Launcher_Run(const char *home, const char *steps);

#endif
