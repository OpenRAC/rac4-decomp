/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 get_thread_id(void);
extern void wait_sema(s32);
extern s32 libc_malloc_lock_owner[];
extern s32 libc_malloc_lock_count[];
extern s32 libc_malloc_lock_sema[];

/* Takes the heap lock: waits on its semaphore unless this thread already holds it, and counts
   the nesting. */
void libc_malloc_lock(void) {
    s32 thread_id = get_thread_id();

    if (libc_malloc_lock_owner[0] == thread_id) {
        libc_malloc_lock_count[0] = libc_malloc_lock_count[0] + 1;
    } else {
        wait_sema(libc_malloc_lock_sema[0]);
        libc_malloc_lock_owner[0] = thread_id;
        libc_malloc_lock_count[0] = libc_malloc_lock_count[0] + 1;
    }
}
