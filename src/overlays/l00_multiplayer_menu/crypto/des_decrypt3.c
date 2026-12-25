/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void des_encrypt2(u64 *data, u64 *ks, s32 enc);

/* Triple DES decryption of one block: the same permutations around decrypt schedule3, encrypt schedule2,
   decrypt schedule1. */
void des_decrypt3(u64 *block, s32 schedule1, s32 schedule2, s32 schedule3) {
    u64 l, r, t;

    l = block[1];
    r = block[0];
    t = ((l >> 4) ^ r) & 0x0F0F0F0F;
    r ^= t;
    l ^= t << 4;
    t = ((r >> 16) ^ l) & 0xFFFF;
    l ^= t;
    r ^= t << 16;
    t = ((l >> 2) ^ r) & 0x33333333;
    r ^= t;
    l ^= t << 2;
    t = ((r >> 8) ^ l) & 0x00FF00FF;
    l ^= t;
    r ^= t << 8;
    t = ((l >> 1) ^ r) & 0x55555555;
    r ^= t;
    l ^= t << 1;
    block[0] = r;
    block[1] = l;
    des_encrypt2(block, schedule3, 0);
    des_encrypt2(block, schedule2, 1);
    des_encrypt2(block, schedule1, 0);
    l = block[1];
    r = block[0];
    t = ((l >> 1) ^ r) & 0x55555555;
    r ^= t;
    l ^= t << 1;
    t = ((r >> 8) ^ l) & 0x00FF00FF;
    l ^= t;
    r ^= t << 8;
    t = ((l >> 2) ^ r) & 0x33333333;
    r ^= t;
    l ^= t << 2;
    t = ((r >> 16) ^ l) & 0xFFFF;
    l ^= t;
    r ^= t << 16;
    t = ((l >> 4) ^ r) & 0x0F0F0F0F;
    r ^= t;
    l ^= t << 4;
    block[0] = r;
    block[1] = l;
}
