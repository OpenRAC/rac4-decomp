/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

/* Rotate v left by n bits. */
static inline u32 rol(u32 v, s32 n) {
    return (v << n) | (v >> (32 - n));
}

/* One 80-step block of the five-word hash whose state `dnas_sha1_init_game` sets up: w holds the 16 message words,
 * expanded in place; the result is added to state. */
void dnas_sha1_compress(u32 *block, u32 *hash_state) {
    u32 a = hash_state[0];
    u32 b = hash_state[1];
    u32 c = hash_state[2];
    u32 d = hash_state[3];
    u32 e = hash_state[4];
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
    hash_state[0] += a;
    hash_state[1] += b;
    hash_state[2] += c;
    hash_state[3] += d;
    hash_state[4] += e;
}
