#ifndef LIBMCRD_H
#define LIBMCRD_H

/* The command that is active or 0, its result, and 1 if a command ended and the game did not
   read its result yet. The test compares them with a record of the emulator. */
void Card_GetState(int *command, int *result, int *isDone);

/* The work in each vertical blank. MemCardStart puts it in slot 7. */
void Card_OnVBlank(void);

#endif
