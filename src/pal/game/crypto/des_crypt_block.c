/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004F66E8. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern u32 des_sp_boxes[8][64];

/* Runs one 8-byte block through the 16 DES rounds with the key schedule ks; the order of the
   schedule decides whether it encrypts or decrypts. */
void des_crypt_block(void *schedule, void *output, void *input) {
    u32 left, right, t, u;
    s32 i;
    u32 *s;

    left = ((u32 *)input)[0];
    right = ((u32 *)input)[1];
    t = ((right >> 4) ^ left) & 0x0f0f0f0f;
    left ^= t;
    right ^= t << 4;
    t = ((left >> 16) ^ right) & 0x0000ffff;
    right ^= t;
    left ^= t << 16;
    t = ((right >> 2) ^ left) & 0x33333333;
    left ^= t;
    right ^= t << 2;
    t = ((left >> 8) ^ right) & 0x00ff00ff;
    right ^= t;
    left ^= t << 8;
    t = ((right >> 1) ^ left) & 0x55555555;
    left ^= t;
    right ^= t << 1;
    t = (right << 1) | (right >> 31);
    right = (left << 1) | (left >> 31);
    left = t;

    s = schedule;
    for (i = 0; i < 32;) {
        u = right ^ s[i];
        t = right ^ s[i + 1];
        t = (t >> 4) | (t << 28);
        left ^= des_sp_boxes[1][t & 0x3f];
        t >>= 8;
        left ^= des_sp_boxes[3][t & 0x3f];
        t >>= 8;
        left ^= des_sp_boxes[5][t & 0x3f];
        t >>= 8;
        left ^= des_sp_boxes[7][t & 0x3f];
        left ^= des_sp_boxes[0][u & 0x3f];
        u >>= 8;
        left ^= des_sp_boxes[2][u & 0x3f];
        u >>= 8;
        left ^= des_sp_boxes[4][u & 0x3f];
        u >>= 8;
        left ^= des_sp_boxes[6][u & 0x3f];
        i += 2;
        u = left ^ s[i];
        t = left ^ s[i + 1];
        t = (t >> 4) | (t << 28);
        right ^= des_sp_boxes[1][t & 0x3f];
        t >>= 8;
        right ^= des_sp_boxes[3][t & 0x3f];
        t >>= 8;
        right ^= des_sp_boxes[5][t & 0x3f];
        t >>= 8;
        right ^= des_sp_boxes[7][t & 0x3f];
        right ^= des_sp_boxes[0][u & 0x3f];
        u >>= 8;
        right ^= des_sp_boxes[2][u & 0x3f];
        u >>= 8;
        right ^= des_sp_boxes[4][u & 0x3f];
        u >>= 8;
        right ^= des_sp_boxes[6][u & 0x3f];
        i += 2;
    }
    left = (left >> 1) | (left << 31);
    right = (right >> 1) | (right << 31);

    t = ((right >> 1) ^ left) & 0x55555555;
    left ^= t;
    right ^= t << 1;
    t = ((left >> 8) ^ right) & 0x00ff00ff;
    right ^= t;
    left ^= t << 8;
    t = ((right >> 2) ^ left) & 0x33333333;
    left ^= t;
    right ^= t << 2;
    t = ((left >> 16) ^ right) & 0x0000ffff;
    right ^= t;
    left ^= t << 16;
    t = ((right >> 4) ^ left) & 0x0f0f0f0f;
    left ^= t;
    right ^= t << 4;
    ((u32 *)output)[0] = left;
    ((u32 *)output)[1] = right;
}
