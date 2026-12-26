/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 delete_sema(s32);
extern s32 dnas_heap_users[];
extern s32 dnas_heap_lock_short[];

/* Drops one use of the heap and deletes its semaphore when the last one goes. */
void dnas_heap_shutdown(void)
{
    s32 users;

    users = dnas_heap_users[0] - 1;
    dnas_heap_users[0] = users;
    if (users == 0) {
        delete_sema(dnas_heap_lock_short[0]);
    }
}
