/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"

extern s32 func_00126BB0(s32);
extern s32 heap_user_count[];
extern s32 heap_lock_sema[];

/* Lowers a shared user count and deletes the shared semaphore when it reaches zero. */
void func_L00_004F34F8(void)
{
    s32 users;

    users = heap_user_count[0] - 1;
    heap_user_count[0] = users;
    if (users == 0) {
        func_00126BB0(heap_lock_sema[0]);
    }
}
