#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct PoolEntry PoolEntry;
struct PoolEntry {
    u32 handle;
    PoolEntry *next;
    PoolEntry *previous;
    void *methods;
};

typedef struct {
    PoolEntry *live[7];
    PoolEntry *free[7];
} PoolLists;

extern PoolLists D_003468F8;
extern u8 *D_00346930[7];
extern u8 guber_proxy_pool_kind_4_buffer[];
extern u8 guber_proxy_kind_4_node_methods[];
extern const s32 guber_pool_capacities[7];
extern s32 D_004B4A60[7];

/* Resets pool 'type': empty live list, every node of the buffer chained into the free list. */
void guber_proxy_pool_reset_kind_4(s32 type)
{
    s32 i;
    u8 *buffer = guber_proxy_pool_kind_4_buffer;

    D_003468F8.live[type] = NULL;
    D_00346930[type] = buffer;
    D_003468F8.free[type] = (PoolEntry *)buffer;
    for (i = 0; i < guber_pool_capacities[type]; i++) {
        PoolEntry *node = (PoolEntry *)(D_00346930[type] + i * D_004B4A60[type]);
        node->methods = guber_proxy_kind_4_node_methods;
        if (i == 0) {
            node->previous = NULL;
        } else {
            node->previous = (PoolEntry *)(D_00346930[type] + (i - 1) * D_004B4A60[type]);
        }
        if (i == guber_pool_capacities[type] - 1) {
            node->next = NULL;
        } else {
            node->next = (PoolEntry *)(D_00346930[type] + (i + 1) * D_004B4A60[type]);
        }
    }
}
