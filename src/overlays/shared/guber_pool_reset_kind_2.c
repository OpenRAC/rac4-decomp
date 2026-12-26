#include "pal/handle_pool.h"
#include "names/level_00.h"
#include "names/levels.h"

extern const s32 guber_pool_capacities[7];
extern s32 guber_pool_node_sizes[7];

extern const OverlayPoolMethods guber_pool_kind_2_node_methods;
extern u8 guber_pool_kind_2_buffer[];

/* Resets pool 'type': empty live list, every node of the buffer chained into the free list. */
void guber_pool_reset_kind_2(s32 type)
{
    s32 i;
    u8 *buffer = guber_pool_kind_2_buffer;

    guber_pool_lists.live[type] = NULL;
    guber_pool_buffers[type] = buffer;
    guber_pool_lists.free[type] = (OverlayPoolNode *)buffer;
    for (i = 0; i < guber_pool_capacities[type]; i++) {
        OverlayPoolNode *node = (OverlayPoolNode *)(guber_pool_buffers[type] + i * guber_pool_node_sizes[type]);
        node->methods = &guber_pool_kind_2_node_methods;
        if (i == 0) {
            node->previous = NULL;
        } else {
            node->previous = (OverlayPoolNode *)(guber_pool_buffers[type] + (i - 1) * guber_pool_node_sizes[type]);
        }
        if (i == guber_pool_capacities[type] - 1) {
            node->next = NULL;
        } else {
            node->next = (OverlayPoolNode *)(guber_pool_buffers[type] + (i + 1) * guber_pool_node_sizes[type]);
        }
    }
}
