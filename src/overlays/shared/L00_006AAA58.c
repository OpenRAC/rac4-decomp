#include "pal/handle_pool.h"

extern const s32 D_004B4998[7];
extern s32 D_004B49E0[7];

extern const OverlayPoolMethods D_004B5F18;
extern u8 D_0035D0E8[];

/* Resets pool 'type': empty live list, every node of the buffer chained into the free list. */
void func_L00_006AAA58(s32 type)
{
    s32 i;
    u8 *buffer = D_0035D0E8;

    D_00343EA0.live[type] = NULL;
    D_00343ED8[type] = buffer;
    D_00343EA0.free[type] = (OverlayPoolNode *)buffer;
    for (i = 0; i < D_004B4998[type]; i++) {
        OverlayPoolNode *node = (OverlayPoolNode *)(D_00343ED8[type] + i * D_004B49E0[type]);
        node->methods = &D_004B5F18;
        if (i == 0) {
            node->previous = NULL;
        } else {
            node->previous = (OverlayPoolNode *)(D_00343ED8[type] + (i - 1) * D_004B49E0[type]);
        }
        if (i == D_004B4998[type] - 1) {
            node->next = NULL;
        } else {
            node->next = (OverlayPoolNode *)(D_00343ED8[type] + (i + 1) * D_004B49E0[type]);
        }
    }
}
