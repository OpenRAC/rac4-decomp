/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 crypto_lock(void);
extern s32 (*crypto_add_lock_callback)(s32 *, s32, s32, char *, s32) __attribute__((section(".data")));

/* Add delta to counter under the specified lock or use the atomic callback.
 * Return the new count or -1 on lock failure. */
s32 crypto_add_lock(void *counter, s32 delta, s32 lock_type, char *file, s32 line) {
    s32 *value = counter;
    s32 ret;

    if (crypto_add_lock_callback != 0) {
        ret = crypto_add_lock_callback(value, delta, lock_type, file, line);
    } else {
        if (((s32 (*)(s32, s32, char *, s32))crypto_lock)(9, lock_type, file, line) == 0) {
            ret = -1;
        } else {
            ret = *value + delta;
            *value = ret;
            if (((s32 (*)(s32, s32, char *, s32))crypto_lock)(10, lock_type, file, line) == 0) {
                ret = -1;
            }
        }
    }
    return ret;
}
