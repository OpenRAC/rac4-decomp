/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 {
    char _p0[0xC];
    s32 fC;
    s32 f10;
    s32 f14;
    char _p18[0x1C - 0x18];
    s32 f1C;
} Type1;

void func_L00_00566440(s32, s32);

/* Closes an owned socket BIO and clears its state. Returns 0 for a null BIO, else 1. */
s32 bio_socket_destroy(Type1 *bio) {
    if (bio == 0) {
        return 0;
    }
    if (bio->f10 != 0) {
        if (bio->fC != 0) {
            func_L00_00566440(bio->f1C, 2);
            func_L00_00566440(bio->f1C, 2);
        }
        bio->fC = 0;
        bio->f14 = 0;
    }
    return 1;
}
