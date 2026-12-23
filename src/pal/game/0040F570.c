/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    u64 *f8;
} Type1;

extern s32 func_004105C0__pal(s32, Type1 *);

s32 func_0040F570(u64 value, Type1 *num) {
    s32 err;

    if (num->f0 <= 0) {
        err = func_004105C0__pal(2, num);
        if (err != 0) {
            return err;
        }
    }
    num->f8[0] = value;
    num->f4 = 1;
    return 0;
}
