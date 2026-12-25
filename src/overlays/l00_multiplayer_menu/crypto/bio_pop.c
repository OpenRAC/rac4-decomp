/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void bio_ctrl(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);

/* Removes a stream from its chain, sends it control code 7 and returns the stream that followed
   it. */
void *bio_pop(void *bio) {
    void *next;
    void *prev;
    void *after;

    if (bio == 0) {
        return 0;
    }
    next = *(void **)((u8 *)bio + 0x24);
    prev = *(void **)((u8 *)bio + 0x28);
    after = next;
    if (prev != 0) {
        *(void **)((u8 *)prev + 0x24) = next;
        after = *(void **)((u8 *)bio + 0x24);
    }
    if (after != 0) {
        *(void **)((u8 *)after + 0x28) = *(void **)((u8 *)bio + 0x28);
    }
    *(void **)((u8 *)bio + 0x24) = 0;
    *(void **)((u8 *)bio + 0x28) = 0;
    bio_ctrl((s32)bio, 7, 0, 0);
    return next;
}
