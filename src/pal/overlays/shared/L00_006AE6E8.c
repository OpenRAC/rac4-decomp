#include "common.h"
#include "pal/handle_pool.h"

/* Per-pool tables: node count, node methods and node stride. */
extern const s32 D_004B49D8[];
extern HandleMethods D_004B4A70;
extern s32 D_004B4AA0[];
extern u8 *D_00346930[];
extern u8 D_003678F0[];

/* Resets pool 'type': empty live list, every node of the buffer chained into the free list. */
void func_L00_006AE6E8(s32 type)
{
    s32 i;
    u8 *buffer = D_003678F0;

    D_00339238.live[type] = NULL;
    D_00346930[type] = buffer;
    D_00339238.free[type] = (HandleEntry *)buffer;
    for (i = 0; i < D_004B49D8[type]; i++) {
        HandleEntry *node = (HandleEntry *)(D_00346930[type] + i * D_004B4AA0[type]);
        node->methods = &D_004B4A70;
        if (i == 0) {
            node->previous = NULL;
        } else {
            node->previous = (HandleEntry *)(D_00346930[type] + (i - 1) * D_004B4AA0[type]);
        }
        if (i == D_004B49D8[type] - 1) {
            node->next = NULL;
        } else {
            node->next = (HandleEntry *)(D_00346930[type] + (i + 1) * D_004B4AA0[type]);
        }
    }
}
