#include "common.h"
#include "names/levels.h"

void *func_L00_005DEBD0(s16 type, s32 arg1, s32 arg2);
void func_L00_0066CCE8(void *object, s32 arg);

/* Puts a moby back in its class's pool, running the class callback or else switching it off, and
   appends it to the free list. Returns 0 when the class has no pool or the callback refuses. */
s32 moby_pool_release(void *moby)
{
    u8 *pool;
    u8 *tail;
    s32 (*callback)(void *);

    pool = func_L00_005DEBD0(
        *(s16 *)((u8 *)moby + 0xBC),
        15,
        16
    );

    if (pool == 0) {
        return 0;
    }

    callback = *(s32 (**)(void *))pool;

    if (callback != 0) {
        if (callback(moby) == 0) {
            return 0;
        }
    } else {
        u16 flags;

        *(s32 *)((u8 *)moby + 0x98) = 0;

        flags = *(u16 *)((u8 *)moby + 0x34);
        flags |= 0x41;
        flags &= 0xEFFF;
        *(u16 *)((u8 *)moby + 0x34) = flags;

        func_L00_0066CCE8(moby, 1);

        *(u16 *)((u8 *)moby + 0x34) |= 2;
    }

    tail = *(u8 **)(pool + 0xC);

    if (tail != 0) {
        *(void **)(tail + 0xB8) = moby;
        *(void **)((u8 *)moby + 0xB8) = 0;
        *(void **)(pool + 0xC) = moby;
    } else {
        *(void **)(pool + 0x8) = moby;
        *(void **)(pool + 0xC) = moby;
        *(void **)((u8 *)moby + 0xB8) = 0;
    }

    return 1;
}
