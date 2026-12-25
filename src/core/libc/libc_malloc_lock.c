/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 func_00126A90(void);
extern void func_00126BE0(s32);
extern s32 libc_malloc_lock_owner[];
extern s32 libc_malloc_lock_count[];
extern s32 libc_malloc_lock_sema[];

/* Takes the heap lock: waits on its semaphore unless this thread already holds it, and counts
   the nesting. */
void libc_malloc_lock(void) {
    s32 thread_id = func_00126A90();

    if (libc_malloc_lock_owner[0] == thread_id) {
        libc_malloc_lock_count[0] = libc_malloc_lock_count[0] + 1;
    } else {
        func_00126BE0(libc_malloc_lock_sema[0]);
        libc_malloc_lock_owner[0] = thread_id;
        libc_malloc_lock_count[0] = libc_malloc_lock_count[0] + 1;
    }
}
