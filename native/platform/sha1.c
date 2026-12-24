/*
 * SHA-1 (sha1.h).
 */
#include <stdio.h>
#include <string.h>

#include "sha1.h"

static unsigned int Left(unsigned int value, int bits) { return value << bits | value >> (32 - bits); }

static void Sha1Block(Sha1 *sha)
{
    unsigned int w[80], a = sha->state[0], b = sha->state[1], c = sha->state[2], d = sha->state[3], e = sha->state[4];
    int i;

    for (i = 0; i < 80; i++) {
        unsigned int f, next;

        w[i] = i < 16 ? (unsigned int)sha->block[i * 4] << 24 | (unsigned int)sha->block[i * 4 + 1] << 16 |
                            (unsigned int)sha->block[i * 4 + 2] << 8 | sha->block[i * 4 + 3]
                      : Left(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
        f = i < 20   ? ((b & c) | (~b & d)) + 0x5A827999u
            : i < 40 ? (b ^ c ^ d) + 0x6ED9EBA1u
            : i < 60 ? ((b & c) | (b & d) | (c & d)) + 0x8F1BBCDCu
                     : (b ^ c ^ d) + 0xCA62C1D6u;
        next = Left(a, 5) + f + e + w[i];
        e = d;
        d = c;
        c = Left(b, 30);
        b = a;
        a = next;
    }
    sha->state[0] += a;
    sha->state[1] += b;
    sha->state[2] += c;
    sha->state[3] += d;
    sha->state[4] += e;
}

void Sha1Start(Sha1 *sha)
{
    static const unsigned int start[5] = { 0x67452301u, 0xEFCDAB89u, 0x98BADCFEu, 0x10325476u, 0xC3D2E1F0u };

    memcpy(sha->state, start, sizeof(start));
    sha->length = 0;
}

void Sha1Add(Sha1 *sha, const unsigned char *data, unsigned int count)
{
    while (count > 0) {
        unsigned int at = sha->length % 64, part = count < 64 - at ? count : 64 - at;

        memcpy(sha->block + at, data, part);
        data += part;
        count -= part;
        sha->length += part;
        if (sha->length % 64 == 0) {
            Sha1Block(sha);
        }
    }
}

void Sha1End(Sha1 *sha, char *text)
{
    static const unsigned char zero[64], one = 0x80;
    unsigned int bits = sha->length * 8, i;
    unsigned char end[8] = { 0, 0, 0, 0, (unsigned char)(bits >> 24), (unsigned char)(bits >> 16),
                             (unsigned char)(bits >> 8), (unsigned char)bits };

    Sha1Add(sha, &one, 1);
    Sha1Add(sha, zero, (120 - sha->length % 64) % 64);
    Sha1Add(sha, end, 8);
    for (i = 0; i < 5; i++) {
        sprintf(text + i * 8, "%08x", sha->state[i]);
    }
}
