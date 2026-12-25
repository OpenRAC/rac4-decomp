/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memset(void *, s32, s32);
extern void crypto_time_compare(void *, void *, s32 *);

typedef struct { s32 f0; s32 f4; s32 f8; } T12;
typedef struct { s32 f0; s32 f4; T12 f8; s32 f14; s32 f18; s32 f1C; } Type2;

/* Default time comparison: compares two optional time values and returns the comparison result. */
s32 ssl_time_compare(T12 *left, T12 *right) {
    Type2 left_request;
    Type2 right_request;
    s32 order;

    libc_memset(&left_request, 0, 0x14);
    libc_memset(&right_request, 0, 0x14);
    if (left != 0) {
        left_request.f8 = *left;
    }
    if (right != 0) {
        right_request.f8 = *right;
    }
    crypto_time_compare(&left_request, &right_request, &order);
    return order;
}
