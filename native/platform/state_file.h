#ifndef STATE_FILE_H
#define STATE_FILE_H
/*
 * The state file: the objects of the game in some passes of the main loop, in the form
 * that the RAM of the PS1 has. tools/native/state.py compares it with a file of the
 * emulator, which tools/native/state_record.lua writes.
 *
 * The program writes each object of the exe and of the current overlay at its PS1 address,
 * with its PS1 layout (gendata_table.h). A pointer becomes the PS1 address of its target,
 * and so does a link of a GPU packet. A pointer to a place that has no PS1 address becomes
 * STATE_NO_ADDRESS. The fixed RAM and the scratchpad (ps1_addr.c) come with no change.
 *
 * The file, with all numbers in little-endian form:
 *
 *   "DSSTATE1", the disc ("us\0\0" or "jp\0\0"), the source ("nat\0" or "emu\0")
 *   for each pass:
 *     "PASS", the number of the pass, the overlay ("sm\0\0", or 4 zeros), the count of pages
 *     for each page: its PS1 address, and 4096 bytes
 *   "ENDS", if the run came to its end
 *
 * A page is there only if it changed after the pass before it in the file. A page that was
 * never there is zero. The scratchpad is a page of 1024 bytes and zeros. The file holds
 * game data: keep it in build/ (CLAUDE.md, rule 1).
 */

#define STATE_NO_ADDRESS 0xBAD0BAD0u

/* Some passes of the main loop. */
typedef struct {
    unsigned int first, last, step;
} PassRange;

/* Read FIRST-LAST/STEP. Null is 1-999999/50. The result is 0 if TEXT is not correct. */
int State_ReadRange(const char *text, PassRange *range);
int State_IsInRange(const PassRange *range, unsigned int pass);

/* Open the file. PASSES is FIRST-LAST/STEP, or null for 1-999999/50. The result is 0 if
   PASSES is not correct. */
int State_Open(const char *path, const char *passes);

/* The next pass starts. Write the objects if the pass is one of PASSES. */
void State_NextPass(void);

/* The run came to its end. The function does nothing if no file is open. */
void State_Close(void);

#endif
