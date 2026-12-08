#include "common.h"

typedef struct OverlayPoolNode OverlayPoolNode;

struct OverlayPoolNode {
    u32 handle;
    s32 owner;
    s32 state;
    OverlayPoolNode *next;
    OverlayPoolNode *previous;
    void *methods;
};

typedef struct {
    OverlayPoolNode *live[7];
    OverlayPoolNode *free[7];
} OverlayPoolHeads;

/* Per-pool tables: node count and node stride. */
extern OverlayPoolHeads D_00343EA0;
extern u8 *D_00343ED8[];
extern const s32 D_004B49D8[];
extern s32 D_004B4A20[];
extern u8 D_004B5EC8[];
extern u8 D_0035D0D8[];

/* Resets pool 'type': empty live list, every node of the buffer chained into the free list. */
void func_L00_006AE048(s32 type)
{
    s32 i;
    u8 *buffer = D_0035D0D8;

    D_00343EA0.live[type] = NULL;
    D_00343ED8[type] = buffer;
    D_00343EA0.free[type] = (OverlayPoolNode *)buffer;
    for (i = 0; i < D_004B49D8[type]; i++) {
        OverlayPoolNode *node = (OverlayPoolNode *)(D_00343ED8[type] + i * D_004B4A20[type]);
        node->methods = D_004B5EC8;
        if (i == 0) {
            node->previous = NULL;
        } else {
            node->previous = (OverlayPoolNode *)(D_00343ED8[type] + (i - 1) * D_004B4A20[type]);
        }
        if (i == D_004B49D8[type] - 1) {
            node->next = NULL;
        } else {
            node->next = (OverlayPoolNode *)(D_00343ED8[type] + (i + 1) * D_004B4A20[type]);
        }
    }
}
