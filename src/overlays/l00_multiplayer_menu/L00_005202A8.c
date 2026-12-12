/* cflags: @ee29 -O2 -G0 */
#include "common.h"

/* C adapted from rac3-decomp func_L39_004E44A8 */

extern char D_004AE338[];
extern s32 func_L00_00537F68(s32 *);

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

/* Answers two queries: 0x102 the name of entry arg2, 0x103 the size in bytes. */
s32 func_L00_005202A8(Type1 *arg0, s32 arg1, s32 arg2, void *arg3) {
    Type2 *key = arg0->f8;
    Type4 *e;
    char *name;

    if (arg1 == 0x102) {
        if (arg2 == 0) {
            e = key->f54;
        } else {
            if (key->f40 < arg2) {
                arg2 = key->f40;
            }
            if (key->f50 == 0) {
                e = 0;
            } else {
                e = key->f50[arg2 - 1];
            }
        }
        if (e == 0 || e->f0 == 0) {
            name = D_004AE338;
        } else {
            name = e->f0->f4;
        }
        *(char **)arg3 = name;
        return 0;
    }
    if (arg1 == 0x103) {
        *(s32 *)arg3 = (func_L00_00537F68(key->f4) + 7) / 8;
        return 0;
    }
    return 2;
}
