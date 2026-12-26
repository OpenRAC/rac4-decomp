#include "common.h"
#include "pal/handle_pool.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

/* Per-pool tables: node count, node methods and node stride. */
extern HandleMethods guber_proxy_kind_4_node_methods;
extern u8 guber_proxy_pool_kind_4_buffer[];

/* Resets pool 'type': empty live list, every node of the buffer chained into the free list. */
void guber_proxy_pool_reset_kind_4(s32 type)
{
    s32 i;
    u8 *buffer = guber_proxy_pool_kind_4_buffer;

    D_00339238.live[type] = NULL;
    D_00346930[type] = buffer;
    D_00339238.free[type] = (HandleEntry *)buffer;
    for (i = 0; i < guber_pool_capacities[type]; i++) {
        HandleEntry *node = (HandleEntry *)(D_00346930[type] + i * D_004B4AA0[type]);
        node->methods = &guber_proxy_kind_4_node_methods;
        if (i == 0) {
            node->previous = NULL;
        } else {
            node->previous = (HandleEntry *)(D_00346930[type] + (i - 1) * D_004B4AA0[type]);
        }
        if (i == guber_pool_capacities[type] - 1) {
            node->next = NULL;
        } else {
            node->next = (HandleEntry *)(D_00346930[type] + (i + 1) * D_004B4AA0[type]);
        }
    }
}
