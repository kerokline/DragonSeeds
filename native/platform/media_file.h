#ifndef MEDIA_FILE_H
#define MEDIA_FILE_H
/*
 * The media file: what the player sees and hears, pass by pass. tools/native/media.py
 * compares it with a file of the emulator, which tools/native/media_record.lua writes.
 *
 * The file, with all numbers in little-endian form:
 *
 *   "DSMEDIA1", the disc ("us\0\0" or "jp\0\0"), the source ("nat\0" or "emu\0")
 *   "PASS": the number of the pass (4 bytes), its time in samples of the sound (8 bytes), and
 *           four numbers of 4 bytes about the GPU work after the pass before it: a hash and the
 *           count of the words in lists, a hash and the count of the images
 *   "PICT": the number of the pass, 1 if the display is on, the width, the height, 16 or 24 bits
 *           for each pixel (5 x 4 bytes), and the pixels as they are in the VRAM
 *   "CALL": the time in samples (8 bytes), the length (4 bytes), and the text of a sound call
 *   "ENDS", if the run came to its end
 *
 * The hash of the words has two rules. The high half of a texture word that the GPU does not use
 * is 0, because the game does not write it. And the two frame buffers give the same hash: a line
 * of the VRAM counts from the start of its buffer. A part of a movie picture gives only its
 * place, because the decoder of the emulator is an approximation (docs/native-plan.md).
 * tools/native/media_record.lua has the same rules.
 *
 * The pictures are from the disc of the player: keep the file in build/ (CLAUDE.md, rule 1).
 */

/* Open the file. PASSES selects the passes with a picture, as in State_Open. The file also has
   the pictures of the MEDIA_NEAR passes before and after each of them, because the emulator can
   be some passes sooner or later. The result is 0 if PASSES is not correct. */
#define MEDIA_NEAR 2
int Media_Open(const char *path, const char *passes);

/* Follow the times of the emulator. The PS1 needs more time for a load, and music that plays goes
   on in that time. So the program waits at each pass, and at each sound call, until the time that
   the file PATH of the emulator has for it. The waves of the two sides then have the same place in
   the music. It does not wait before the end of the logo movie, because the disc is the clock of the
   movie. The program stops if PATH is not such a file. Call this function after Media_Open.

   LATE is how late the program can be before it waits, in quarters of a vertical blank, or null
   for MEDIA_LATE. A card command ends at a vertical blank, so a part of one can decide if a menu
   goes on at this pass or at the next. Another LATE then gives the passes of the emulator. The
   result is 0 if LATE is not correct. */
#define MEDIA_LATE 6
int Media_FollowTimes(const char *path, const char *late);

/* The next pass starts. */
void Media_NextPass(void);

/* A word for the GPU, before the GPU gets it. PORT is as in GpuListener. */
void Media_AddGpuWord(int port, unsigned int word);

/* The run came to its end. The function does nothing if no file is open. */
void Media_Close(void);

#endif
