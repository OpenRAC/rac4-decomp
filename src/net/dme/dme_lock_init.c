/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u8 initialized; u8 f1[3]; u32 hold_count, owner_thread, fC, f10; } DmeLock;
extern s32 dme_create_semaphore(DmeLock *);
/* Clears the context and marks it active if initialization succeeds. */
s32 dme_lock_init(DmeLock *arg0) {
    s32 result;
    if (arg0 == NULL) return 2;
    arg0->initialized = 0;
    arg0->hold_count = 0;
    arg0->owner_thread = 0;
    result = dme_create_semaphore(arg0);
    if (result == 0) arg0->initialized = 1;
    return result;
}
