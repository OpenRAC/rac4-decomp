/* Not matching yet: BYTES 13/272 (9 words differ). Allocates and initializes a list node. Owner and live head registers are exchanged.
 * Reproduce with python tools/check_func.py --version pal func_L00_006ADA10 nonmatching/pal/shared/func_L00_006ADA10.c --diff
 */
#include "common.h"

typedef struct OverlayPoolNode OverlayPoolNode;

typedef struct {
    u8 pad00[8];
    void (*init)(OverlayPoolNode *);
} OverlayPoolMethods;

struct OverlayPoolNode {
    u32 handle;
    s32 owner, state;
    OverlayPoolNode *next, *previous;
    OverlayPoolMethods *methods;
};

typedef struct {
    OverlayPoolNode *live[7];
    OverlayPoolNode *free[7];
} OverlayPoolHeads;

extern OverlayPoolHeads D_00343EA0, D_003468F8;
extern u8 *D_00343ED8[7], *D_00346930[7];
extern s32 D_L00_004B49D8[7], D_L00_004B4A20[7], D_L00_004B4AA0[7];
extern u8 D_0035D0A0[], D_003678F0[];
extern OverlayPoolMethods D_L00_004B49F8, D_L00_004B4A70;


#include "pal/handle_pool.h"

extern s32 D_002234A0;
extern s32 func_00511318(s32, s32, s32);
extern HandleEntry *func_00512528(u32 *, s32);

OverlayPoolNode *func_L00_006ADA10(s32 group, s32 owner, s32 target) {
    s32 current = D_002234A0;
    OverlayPoolNode **free = &D_00343EA0.free[group];
    OverlayPoolNode *node = *free;
    OverlayPoolNode **live = &D_00343EA0.live[group];

    if (owner != -1) {
        current = owner;
    }
    if (node == NULL) {
        goto empty;
    }

    *free = node->next;
    (*free)->previous = NULL;
    node->previous = NULL;
    node->next = *live;
    if (*live != NULL) {
        (*live)->previous = node;
    }
    *live = node;
    node->handle = func_00511318(group, current, ((u8 *)node - D_00343ED8[group]) / D_L00_004B4A20[group]);
    node->state = 1;
    node->owner = target;
    node->methods->init(node);

    if (D_002234A0 != -1 && target == D_002234A0) {
        func_00512528(&node->handle, 1);
    }
    return node;
empty:
    return NULL;
}
