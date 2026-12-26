/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_semaphore_wait(void *object);
extern s32 dme_current_thread(s32 *arg0);

typedef struct { u8 initialized; u8 pad[3]; s32 depth; s32 owner_thread; } DmeRecursiveLock;

/* Takes a recursive lock: waits on the semaphore unless the current thread already owns it, then
   raises the depth and writes it to depth if given. Returns 0 or an error. */
s32 dme_lock_enter(DmeRecursiveLock *lock, s32 *depth) {
    s32 thread;
    s32 status;
    if (lock == NULL) return 2;
    if (lock->initialized != 1) return 2;
    status = dme_current_thread(&thread);
    if (status != 0) return status;
    if (lock->depth != 0 && thread == lock->owner_thread) {
        lock->depth = lock->depth + 1;
    } else {
        status = dme_semaphore_wait(lock);
        if (status != 0) return status;
        status = dme_current_thread(&lock->owner_thread);
        if (status != 0) return status;
        lock->depth = lock->depth + 1;
    }
    if (depth != NULL) *depth = lock->depth;
    return 0;
}
