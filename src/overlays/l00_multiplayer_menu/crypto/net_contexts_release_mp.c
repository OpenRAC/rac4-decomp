/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_00126A90(void);
extern int func_00126BB0();
extern s32 func_L00_00566950(void);
extern void net_unlock_mp(void);
extern void func_L00_005670A8(u8 *a0);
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
        id = func_00126A90();
    }
    if (func_L00_00566950() < 0) {
        return -1;
    }
    if (id == -1) {
        context = (u8 *)net_context_head[0];
        while (context != NULL) {
            func_L00_005670A8(context);
            context = (u8 *)net_context_head[0];
        }
    } else {
        context = (u8 *)net_context_head[0];
        while (context != NULL) {
            if (id == *(s32 *)(context + 0x8)) {
                func_L00_005670A8(context);
                break;
            }
            context = *(u8 **)(context + 0x0);
        }
    }
    count = net_context_count[0];
    if (count <= 0) {
        func_00126BB0(net_lock_semaphore[0]);
        net_lock_semaphore[0] = -1;
        return 0;
    }
    net_unlock_mp();
    return 0;
}
