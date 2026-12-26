/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"

typedef struct DmeLock DmeLock;
struct DmeLock {
    u8 initialized;
    char _p1[0x3];
    s32 hold_count;
    s32 owner_thread;
};

extern s32 dme_current_thread(s32 *arg0);
extern s32 dme_semaphore_signal(void *object);

/* Drops one hold on the slot if owned by the current id; frees it at zero. */
s32 dme_lock_release(DmeLock *arg0, s32 *arg1) {
    s32 id;
    s32 ret;

    if (arg0 == NULL) {
        return 2;
    }
    if (arg0->initialized != 1) {
        return 2;
    }
    ret = dme_current_thread(&id);
    if (ret != 0) {
        return ret;
    }
    if (id != arg0->owner_thread) {
        return 0x385;
    }
    if (arg0->hold_count == 0) {
        return 0x386;
    }
    arg0->hold_count--;
    if (arg1 != NULL) {
        *arg1 = arg0->hold_count;
    }
    if (arg0->hold_count == 0) {
        arg0->owner_thread = 0;
        ret = dme_semaphore_signal(arg0);
        if (ret != 0) {
            return ret;
        }
    }
    return 0;
}
