/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_004BECF0. */
extern s32 (*crypto_add_lock_callback)(s32 *, s32, s32, const char *, s32) __attribute__((section(".data")));
extern s32 crypto_lock_pal(s32, s32, const char *, s32);

s32 crypto_add_lock(s32 *counter, s32 delta, s32 group, const char *file, s32 line)
{
    s32 result;
    if (crypto_add_lock_callback != NULL) {
        result = crypto_add_lock_callback(counter, delta, group, file, line);
    } else {
        if (crypto_lock_pal(9, group, file, line) == 0) {
            result = -1;
        } else {
            result = *counter + delta;
            *counter = result;
            if (crypto_lock_pal(10, group, file, line) == 0) {
                result = -1;
            }
        }
    }
    return result;
}
