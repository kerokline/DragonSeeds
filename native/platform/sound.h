#ifndef SOUND_H
#define SOUND_H
/*
 * The sound of the program: the sound chip (spu.h), its time, and the places where its
 * samples go. The library functions are in libsnd.c.
 *
 * The frame clock drives the chip. In each step of the clock, the chip makes the samples
 * of one vertical blank. So the time of the host changes no sound, and a run with the same
 * input gives the same samples.
 */

/* The most samples in one vertical blank. The usual count is 737 or 738. */
#define SOUND_FRAME_MAX 738

/* The registers of the chip, as the distance from 0x1F801C00, and its memory. */
void Sound_Write(unsigned int offset, unsigned int value);
unsigned int Sound_Read(unsigned int offset);
void Sound_WriteRam(unsigned int address, const void *data, unsigned int size);

/* Start the chip. After this, each step of the frame clock makes samples. */
void Sound_Start(void);

/* Set the function that gets the samples of each vertical blank: left and right, 44,100 a
   second. Null removes it. */
typedef void (*SoundOutput)(const short *samples, int frames);
void Sound_SetOutput(SoundOutput output);

/* Also write all samples to a WAV file. The file is complete when the program ends. */
void Sound_OpenWave(const char *path);

#endif
