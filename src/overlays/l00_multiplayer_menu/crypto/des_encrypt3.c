/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

void des_encrypt2(u64 *block, s32 key, s32 mode);

#define PERM(a, b, n, m) t = ((a >> n) ^ b) & m; b ^= t; a ^= t << n

/* Triple DES encryption of one block: initial permutation, encrypt with schedule1, decrypt with schedule2,
   encrypt with schedule3, final permutation. */
void des_encrypt3(u64 *block, s32 schedule1, s32 schedule2, s32 schedule3) {
    u64 l, r, t;

    l = block[1];
    r = block[0];
    PERM(l, r, 4, 0x0F0F0F0F);
    PERM(r, l, 16, 0xFFFF);
    PERM(l, r, 2, 0x33333333);
    PERM(r, l, 8, 0x00FF00FF);
    PERM(l, r, 1, 0x55555555);
    block[0] = r;
    block[1] = l;
    des_encrypt2(block, schedule1, 1);
    des_encrypt2(block, schedule2, 0);
    des_encrypt2(block, schedule3, 1);
    l = block[1];
    r = block[0];
    PERM(l, r, 1, 0x55555555);
    PERM(r, l, 8, 0x00FF00FF);
    PERM(l, r, 2, 0x33333333);
    PERM(r, l, 16, 0xFFFF);
    PERM(l, r, 4, 0x0F0F0F0F);
    block[0] = r;
    block[1] = l;
}
