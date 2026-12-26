/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern unsigned int md5_round_constants[];
extern unsigned char md5_word_order[];
extern int md5_endian_probe[];

/* Runs the four MD5 rounds on one 64-byte block and adds the result to the four state words.
   Swaps the block's bytes first if the endianness probe calls for it. */
void md5_transform(unsigned int *state, unsigned int *block)
{
    unsigned int a, b, c, d;
    long t;
    int i, shift, step;
    unsigned int *p;
    unsigned long v;

    shift = 0;
    step = 0;
    a = state[0];
    b = state[1];
    c = state[2];
    d = state[3];
    if (md5_endian_probe[0] != *(unsigned char *)md5_endian_probe) {
        p = block;
        for (i = 0; i < 16; i++) {
            v = *p;
            v = ((v & 0xFF00FF00) >> 8) | ((v & 0x00FF00FF) << 8);
            *p++ = (v << 16) | ((v & 0xFFFFFFFF) >> 16);
        }
    }
    for (i = 0; i < 16; i++) {
        if (!(i & 3))
            shift = 7;
        else
            shift += 5;
        a = a + md5_round_constants[i] + (((c ^ d) & b) ^ d) + block[i];
        a = (a << shift) | (a >> (32 - shift));
        a += b;
        t = a;
        a = d;
        d = c;
        c = b;
        b = t;
    }
    for (i = 16; i < 32; i++) {
        shift += step;
        if (!(i & 3)) {
            shift = 5;
            step = 4;
        } else {
            step++;
        }
        a = a + md5_round_constants[i] + (((b ^ c) & d) ^ c) + block[md5_word_order[i]];
        a = (a << shift) | (a >> (32 - shift));
        a += b;
        t = a;
        a = d;
        d = c;
        c = b;
        b = t;
    }
    for (i = 32; i < 48; i++) {
        shift += 7;
        if (!(i & 3))
            shift = 4;
        else if (!(i & 1))
            shift -= 2;
        a = a + md5_round_constants[i] + (b ^ c ^ d) + block[md5_word_order[i]];
        a = (a << shift) | (a >> (32 - shift));
        a += b;
        t = a;
        a = d;
        d = c;
        c = b;
        b = t;
    }
    for (i = 48; i < 64; i++) {
        shift += step;
        if (!(i & 3)) {
            shift = 6;
            step = 4;
        } else {
            step++;
        }
        a = a + md5_round_constants[i] + ((~d | b) ^ c) + block[md5_word_order[i]];
        a = (a << shift) | (a >> (32 - shift));
        a += b;
        t = a;
        a = d;
        d = c;
        c = b;
        b = t;
    }
    a += state[0];
    b += state[1];
    c += state[2];
    d += state[3];
    state[0] = a;
    state[1] = b;
    state[2] = c;
    state[3] = d;
}
