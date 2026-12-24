#include "common.h"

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
extern u8 D_003678F0[];
extern u8 D_004B4A30[];
extern const s32 D_004B4998[7];
extern s32 D_004B4A60[7];

/* Resets pool 'type': empty live list, every node of the buffer chained into the free list. */
void func_L00_006AAEC8(s32 type)
{
    s32 i;
    u8 *buffer = D_003678F0;

    D_003468F8.live[type] = NULL;
    D_00346930[type] = buffer;
    D_003468F8.free[type] = (PoolEntry *)buffer;
    for (i = 0; i < D_004B4998[type]; i++) {
        PoolEntry *node = (PoolEntry *)(D_00346930[type] + i * D_004B4A60[type]);
        node->methods = D_004B4A30;
        if (i == 0) {
            node->previous = NULL;
        } else {
            node->previous = (PoolEntry *)(D_00346930[type] + (i - 1) * D_004B4A60[type]);
        }
        if (i == D_004B4998[type] - 1) {
            node->next = NULL;
        } else {
            node->next = (PoolEntry *)(D_00346930[type] + (i + 1) * D_004B4A60[type]);
        }
    }
}
