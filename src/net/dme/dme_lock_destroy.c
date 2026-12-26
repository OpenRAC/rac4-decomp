/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_semaphore_delete(void *object);

/* Destroys an initialized lock. Returns 0, 2 for a missing or uninitialized lock or the
   semaphore error. */
s32 dme_lock_destroy(u8 *lock) {
    s32 result;

    if (lock == 0) return 2;
    if (*lock != 1) return 2;
    result = dme_semaphore_delete(lock);
    if (result == 0) *lock = 0;
    return result;
}
