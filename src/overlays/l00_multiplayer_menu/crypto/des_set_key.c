/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad[0x1C];
    s32 check_des_keys;
} CryptoLibState;

extern CryptoLibState *func_00517808(void);
s32 des_check_key_parity(u8 *key);
s32 des_is_weak_key(u8 *key);
extern s32 des_double_shifts[];
extern const unsigned long des_key_tables[][64];

#define PERM_OP(a, b, t, n, m) ((t) = ((((a) >> (n)) ^ (b)) & (m)), (b) ^= (t), (a) ^= ((t) << (n)))
#define HPERM_OP(a, t, n, m) ((t) = ((((a) << (16 - (n))) ^ (a)) & (m)), (a) = (a) ^ (t) ^ (t >> (16 - (n))))
#define ROTATE(a, n) (((a) >> (n)) + ((a) << (32 - (n))))

/* Expands a DES key into its 16 round subkeys. When key checking is on, returns -1 for bad
   parity and -2 for a weak key; otherwise 0. */
s32 des_set_key(u8 *key, unsigned long *schedule) {
    unsigned long c, d, t, s, t2;
    u8 *bytes;
    s32 i;

    if (func_00517808()->check_des_keys) {
        if (!des_check_key_parity(key)) {
            return -1;
        }
        if (des_is_weak_key(key)) {
            return -2;
        }
    }

    bytes = key;
    c = (unsigned long)bytes[0];
    c |= (unsigned long)bytes[1] << 8;
    c |= (unsigned long)bytes[2] << 16;
    c |= (unsigned long)bytes[3] << 24;
    d = (unsigned long)bytes[4];
    d |= (unsigned long)bytes[5] << 8;
    d |= (unsigned long)bytes[6] << 16;
    d |= (unsigned long)bytes[7] << 24;

    PERM_OP(d, c, t, 4, 0x0f0f0f0fUL);
    HPERM_OP(c, t, -2, 0xcccc0000UL);
    HPERM_OP(d, t, -2, 0xcccc0000UL);
    PERM_OP(d, c, t, 1, 0x55555555UL);
    PERM_OP(c, d, t, 8, 0x00ff00ffUL);
    PERM_OP(d, c, t, 1, 0x55555555UL);
    d = (((d & 0x000000ffUL) << 16) | (d & 0x0000ff00UL) |
         ((d & 0x00ff0000UL) >> 16) | ((c & 0xf0000000UL) >> 4));
    c &= 0x0fffffffUL;

    for (i = 0; i < 16; i++) {
        if (des_double_shifts[i]) {
            c = ((c >> 2) | (c << 26));
            d = ((d >> 2) | (d << 26));
        } else {
            c = ((c >> 1) | (c << 27));
            d = ((d >> 1) | (d << 27));
        }
        c &= 0x0fffffffUL;
        d &= 0x0fffffffUL;
        s = des_key_tables[0][(c) & 0x3f] |
            des_key_tables[1][((c >> 6) & 0x03) | ((c >> 7) & 0x3c)] |
            des_key_tables[2][((c >> 13) & 0x0f) | ((c >> 14) & 0x30)] |
            des_key_tables[3][((c >> 20) & 0x01) | ((c >> 21) & 0x06) | ((c >> 22) & 0x38)];
        t = des_key_tables[4][(d) & 0x3f] |
            des_key_tables[5][((d >> 7) & 0x03) | ((d >> 8) & 0x3c)] |
            des_key_tables[6][(d >> 15) & 0x3f] |
            des_key_tables[7][((d >> 21) & 0x0f) | ((d >> 22) & 0x30)];

        t2 = ((t << 16) | (s & 0x0000ffffUL)) & 0xffffffffUL;
        *(schedule++) = ROTATE(t2, 30) & 0xffffffffUL;
        t2 = ((s >> 16) | (t & 0xffff0000UL));
        *(schedule++) = ROTATE(t2, 26) & 0xffffffffUL;
    }
    return 0;
}
