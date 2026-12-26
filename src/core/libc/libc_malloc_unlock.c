#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void signal_sema(s32);
extern s32 libc_malloc_lock_owner[];
extern s32 libc_malloc_lock_count[];
extern s32 libc_malloc_lock_sema[];

/* Releases one level of the heap lock and signals its semaphore when the last level is released. */
void libc_malloc_unlock(void) {
    libc_malloc_lock_count[0] = libc_malloc_lock_count[0] - 1;
    if (libc_malloc_lock_count[0] == 0) {
        libc_malloc_lock_owner[0] = -1;
        signal_sema(libc_malloc_lock_sema[0]);
    }
}
