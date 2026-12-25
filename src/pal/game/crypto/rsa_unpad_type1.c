/* cflags: -O2 -G0 -fno-strict-aliasing @ee296 @eeas */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050C9E8. */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    char _p0[0x30];
    u8 *f30;
} S;

typedef struct {
    u8 *f0;
    u32 f4;
} O;

/* Checks PKCS#1 type 1 padding (00 01, FF bytes, 00) and points out at the data behind it.
   Returns 0x20C when it is malformed. */
s32 rsa_unpad_type1(S *padder, O *data, u32 block_size) {
    u8 *p = padder->f30;
    u32 i;

    if (p[0] != 0 || p[1] != 1) {
        return 0x20C;
    }
    for (i = 2; i < block_size; i++) {
        if (p[i] != 0xFF) {
            break;
        }
    }
    i++;
    if (i > block_size || p[i - 1] != 0) {
        return 0x20C;
    }
    data->f4 = block_size - i;
    data->f0 = padder->f30 + i;
    return 0;
}
