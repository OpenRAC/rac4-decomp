/* cflags: -G0 */
#include "common.h"

extern s32 func_01EE7B9C(s32);

/* Forwards the page argument to func_01EE7B9C. */
s32 func_01EEF3F8(s32 a0, s32 page) {
    return func_01EE7B9C(page);
}
