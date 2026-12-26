/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 get_thread_id(void);
extern int delete_sema();
extern s32 net_lock(void);
extern void net_unlock_mp(void);
extern void net_context_free(u8 *a0);
extern s32 net_lock_semaphore[];
extern s32 net_context_count[];
extern void *net_context_head[];

/* Frees the context of one thread (the calling thread when thread_id is 0, every context when it is
   -1) and deletes the lock semaphore once none remain. Returns 0 or -1. */
s32 net_contexts_release_mp(s32 thread_id) {
    s32 id;
    s32 count;
    u8 *context;

    id = thread_id;
    if (id == 0) {
        id = get_thread_id();
    }
    if (net_lock() < 0) {
        return -1;
    }
    if (id == -1) {
        context = (u8 *)net_context_head[0];
        while (context != NULL) {
            net_context_free(context);
            context = (u8 *)net_context_head[0];
        }
    } else {
        context = (u8 *)net_context_head[0];
        while (context != NULL) {
            if (id == *(s32 *)(context + 0x8)) {
                net_context_free(context);
                break;
            }
            context = *(u8 **)(context + 0x0);
        }
    }
    count = net_context_count[0];
    if (count <= 0) {
        delete_sema(net_lock_semaphore[0]);
        net_lock_semaphore[0] = -1;
        return 0;
    }
    net_unlock_mp();
    return 0;
}
