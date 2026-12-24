#ifndef SHA1_H
#define SHA1_H
/*
 * SHA-1: the program uses it to compare a file of the disc with a known file.
 */
typedef struct {
    unsigned int state[5];
    unsigned char block[64];
    unsigned int length; /* the largest file is smaller than 512 MB */
} Sha1;

void Sha1Start(Sha1 *sha);
void Sha1Add(Sha1 *sha, const unsigned char *data, unsigned int count);

/* TEXT gets 40 hexadecimal digits and a zero. */
void Sha1End(Sha1 *sha, char *text);

#endif
