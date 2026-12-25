#include "common.h"
#include "names/levels.h"

extern void *func_L00_005DEBD0(s32, s32, s32);

/* Returns how many mobys wait in the free pool of a class. */
s32 moby_pool_free_count(s32 class_id) {
    u8 *node = func_L00_005DEBD0(class_id, 0xF, 0x10);
    s32 n;
    if (node == 0) {
        return 0;
    }
    node = *(u8 **)(node + 8);
    n = 0;
    while (node != 0) {
        node = *(u8 **)(node + 0xB8);
        n++;
    }
    return n;
}
