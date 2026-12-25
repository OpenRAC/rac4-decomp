/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* C adapted from rac3-decomp func_L39_004E44A8 */

extern char D_004AE338[];
extern s32 bn_num_bits(s32 *);

typedef struct Type3 {
    s32 f0;
    char *f4;
} Type3;

typedef struct Type4 {
    Type3 *f0;
} Type4;

typedef struct Type2 {
    s32 f0;
    s32 f4[15];
    s32 f40;
    s32 pad44[3];
    Type4 **f50;
    Type4 *f54;
} Type2;

typedef struct Type1 {
    s32 pad0[2];
    Type2 *f8;
} Type1;

/* Answers two RSA method queries: 0x102 the algorithm name of entry index (0 is the default),
   0x103 the modulus size in bytes. */
s32 func_L00_005202A8(Type1 *ctx, s32 command, s32 index, void *result) {
    Type2 *key = ctx->f8;
    Type4 *e;
    char *name;

    if (command == 0x102) {
        if (index == 0) {
            e = key->f54;
        } else {
            if (key->f40 < index) {
                index = key->f40;
            }
            if (key->f50 == 0) {
                e = 0;
            } else {
                e = key->f50[index - 1];
            }
        }
        if (e == 0 || e->f0 == 0) {
            name = D_004AE338;
        } else {
            name = e->f0->f4;
        }
        *(char **)result = name;
        return 0;
    }
    if (command == 0x103) {
        *(s32 *)result = (bn_num_bits(key->f4) + 7) / 8;
        return 0;
    }
    return 2;
}
