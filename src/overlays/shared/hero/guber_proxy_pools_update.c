#include "common.h"
#include "names/levels.h"

extern u8 *D_003468F8[];
typedef void (*NodeMethod)(void *);

/* Walks linked lists 1 to 6 at D_003468F8 and calls the virtual method at +0x10 of each node;
   the next node is read before the call. */
void guber_proxy_pools_update(void) {
    s32 i = 0;
    do {
        if (i != 0) {
            u8 *node = D_003468F8[i];
            if (node != 0) {
                do {
                    u8 *current = node;
                    node = *(u8 **)(node + 4);
                    (*(NodeMethod *)(*(u8 **)(current + 0xC) + 0x10))(current);
                } while (node != 0);
            }
        }
        i++;
    } while (i < 7);
}
