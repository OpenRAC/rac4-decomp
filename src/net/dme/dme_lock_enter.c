/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 func_01EAA020(void *object);
extern s32 dme_current_thread(s32 *arg0);

typedef struct { u8 f0; u8 pad[3]; s32 f4; s32 f8; } Type1;

/* Takes a recursive lock: waits on the semaphore unless the current thread already owns it, then
   raises the depth and writes it to depth if given. Returns 0 or an error. */
s32 dme_lock_enter(Type1 *lock, s32 *depth) {
    s32 thread;
    s32 status;
    if (lock == NULL) return 2;
    if (lock->f0 != 1) return 2;
    status = dme_current_thread(&thread);
    if (status != 0) return status;
    if (lock->f4 != 0 && thread == lock->f8) {
        lock->f4 = lock->f4 + 1;
    } else {
        status = func_01EAA020(lock);
        if (status != 0) return status;
        status = dme_current_thread(&lock->f8);
        if (status != 0) return status;
        lock->f4 = lock->f4 + 1;
    }
    if (depth != NULL) *depth = lock->f4;
    return 0;
}
