#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 *guber_pool_lists[];
typedef void (*NodeMethod)(void *);

/* Walks the seven linked lists at `guber_pool_lists` and calls the virtual method at +0xC of each node;
   the next node is read before the call. */
void guber_pools_update_level(void) {
    s32 i = 0;
    do {
        u8 *node = guber_pool_lists[i];
        if (node != 0) {
            do {
                u8 *current = node;
                node = *(u8 **)(node + 0xC);
                (*(NodeMethod *)(*(u8 **)(current + 0x14) + 0xC))(current);
            } while (node != 0);
        }
        i++;
    } while (i < 7);
}
