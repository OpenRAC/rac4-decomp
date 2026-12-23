/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
extern s32 func_003FF588(void *, void *, void *, void *, void *, void *, void *, void *);

/* Encrypt n blocks of 16 bytes from a1 to a2 with the context a0. Return 0, the cipher's error,
 * or -2 when it did not write all of them. */
s32 func_003F8B40(s32 a0, s32 a1, s32 a2, s32 n) {
    s32 out;
    s32 bits;
    s32 r;

    do {
        bits = n * 16;
        r = func_003FF588((void *)a0, (void *)a2, &out, (void *)bits, (void *)a1, (void *)bits, 0, 0);
        if (r != 0) {
            break;
        }
        if (out != bits) {
            r = -2;
        }
    } while (0);
    return r;
}
