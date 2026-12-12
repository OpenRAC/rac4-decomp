/* PAL SCES_532.85 near miss. BYTES 13/272 (9 words differ).
 * First differing words at +0x28, +0x2C, +0x38, +0x3C.
 * The live head and owner use different registers. The pool layout comes from the shared header.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_006ADA10 nonmatching/pal/shared/func_L00_006ADA10.c --diff
 */
#include "pal/handle_pool.h"

struct OverlayPoolMethods {
    u8 pad00[8];
    void (*init)(OverlayPoolNode *);
};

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
    node->handle = func_00511318(group, current, ((u8 *)node - D_00343ED8[group]) / D_004B4A20[group]);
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
