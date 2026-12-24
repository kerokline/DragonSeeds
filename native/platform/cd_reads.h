#ifndef CD_READS_H
#define CD_READS_H
/*
 * The reads of CdRead (libcd.c), for another part of the platform layer.
 */
typedef struct {
    void *buffer;
    int sector; /* the first one */
    int count;  /* sectors */
} CdRead;

typedef void (*CdReadListener)(const CdRead *read);

/* Call STARTS before the first sector of each read goes to the buffer, and ENDS when
   the last one is there. A listener can be null. */
void Cd_SetReadListeners(CdReadListener starts, CdReadListener ends);

/*
 * A stream: the drive reads from the last position and does not stop (the command
 * ReadS). The listener gets the data of each sector. If MODE has the bit 0x40,
 * the sectors with sound go to the decoder (xa.h).
 * Null: the sectors go nowhere. The command Pause ends the stream.
 */
typedef void (*CdStreamListener)(const unsigned char *data);
void Cd_SetStreamListener(CdStreamListener listener);
void Cd_StartStream(int mode);

#endif
