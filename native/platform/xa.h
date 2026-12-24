#ifndef XA_H
#define XA_H
/*
 * The sound of the CD (XA): the sectors with sound that the drive reads, for the CD input
 * of the sound chip.
 *
 * The drive gives a sector (libcd.c, cd_stream.c), and the sound of the program takes the
 * samples (sound.c). The two have different steps, so the samples wait here for a short
 * time. A sound starts one vertical blank after its first sector.
 */

/* A sector of the disc with sound, all of its bytes. If the sector has another form than
   the sectors on the two discs, the program stops. */
void Xa_PlaySector(const unsigned char *raw);

/* A new sound starts: the decoder forgets the last samples. */
void Xa_Start(void);

/* The volume of the CD sound: left to left, left to right, right to right, right to left.
   0x80 is the full volume. */
void Xa_SetVolume(const unsigned char *volume);

/* Take FRAMES samples, left and right, 44,100 a second. If the CD gives fewer samples, the
   others are 0. The result is 0 if there are none, and then OUT does not change. */
int Xa_Read(short *out, int frames);

/* Decode one part of a sector (128 bytes) to 28 samples of the unit UNIT, 0 to 7. HISTORY has
   the last sample and the one before it. For the test. */
void Xa_DecodeUnit(const unsigned char *part, int unit, short *out, int *history);

#endif
