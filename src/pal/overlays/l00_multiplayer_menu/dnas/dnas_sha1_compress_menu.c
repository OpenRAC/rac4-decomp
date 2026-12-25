/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

/* Rotate v left by n bits. */
static inline u32 rol(u32 v, s32 n) {
    return (v << n) | (v >> (32 - n));
}

/* Runs the 80 SHA-1 steps over a 16-word block, expanding the message words in place, and adds
   the result to the five state words. */
void dnas_sha1_compress_menu(u32 *block, u32 *state) {
    u32 a = state[0];
    u32 b = state[1];
    u32 c = state[2];
    u32 d = state[3];
    u32 e = state[4];
    u32 temp;
    s32 t = 0;
    s32 s;

    for (; t < 20; t++) {
        s = t & 0xF;
        if (t >= 16) {
            block[s] = rol(block[(s + 13) & 0xF] ^ block[(s + 8) & 0xF] ^ block[(s + 2) & 0xF] ^ block[s], 1);
        }
        temp = rol(a, 5) + ((b & c) | (~b & d)) + e + block[s] + 0x5A827999;
        e = d;
        d = c;
        c = rol(b, 30);
        b = a;
        a = temp;
    }

    for (; t < 40; t++) {
        s = t & 0xF;
        if (t >= 16) {
            block[s] = rol(block[(s + 13) & 0xF] ^ block[(s + 8) & 0xF] ^ block[(s + 2) & 0xF] ^ block[s], 1);
        }
        temp = rol(a, 5) + (b ^ c ^ d) + e + block[s] + 0x6ED9EBA1;
        e = d;
        d = c;
        c = rol(b, 30);
        b = a;
        a = temp;
    }

    for (; t < 60; t++) {
        s = t & 0xF;
        if (t >= 16) {
            block[s] = rol(block[(s + 13) & 0xF] ^ block[(s + 8) & 0xF] ^ block[(s + 2) & 0xF] ^ block[s], 1);
        }
        temp = rol(a, 5) + ((b & (c | d)) | (c & d)) + e + block[s] + 0x8F1BBCDC;
        e = d;
        d = c;
        c = rol(b, 30);
        b = a;
        a = temp;
    }

    for (; t < 80; t++) {
        s = t & 0xF;
        if (t >= 16) {
            block[s] = rol(block[(s + 13) & 0xF] ^ block[(s + 8) & 0xF] ^ block[(s + 2) & 0xF] ^ block[s], 1);
        }
        temp = rol(a, 5) + (b ^ c ^ d) + e + block[s] + 0xCA62C1D6;
        e = d;
        d = c;
        c = rol(b, 30);
        b = a;
        a = temp;
    }
    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    state[4] += e;
}
