/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 delete_sema(s32);
extern s32 heap_user_count[];
extern s32 heap_lock_sema[];

/* Lowers a shared user count and deletes the shared semaphore when it reaches zero. */
void dnas_release_shared(void)
{
    s32 users;

    users = heap_user_count[0] - 1;
    heap_user_count[0] = users;
    if (users == 0) {
        delete_sema(heap_lock_sema[0]);
    }
}
