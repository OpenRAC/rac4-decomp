/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
/*
 * PAL SCES_532.85 near miss. SIZE ours 132 / disc 136.
 *
 * This replaces the older loop draft with the canonical D_00167F38 binding. The preheader,
 * pointer register and final branch/delay-slot pair still differ. The looked-up node must
 * remain live throughout the singly linked list walk.
 *
 * Reproduce from the clone root:
 *   python3 tools/check_func.py --version pal func_01EC97D0 nonmatching/pal/net/func_01EC97D0.c --diff
 */
#include "net_transfer_record.h"

typedef struct Node {
    u8 pad[0x4C];
    struct Node *f4C;
} Node;

typedef struct {
    u8 pad[0x12C];
    Node *f12C;
} Context;

extern s32 func_01EC98E8(u32);

/* Append a looked-up node if it is absent from the registration list. */
s32 func_01EC97D0(u32 id)
{
    Node *node = (Node *)func_01EC98E8(id);
    Context *context;
    Node *p;

    if (node != NULL) {
        context = (Context *)D_00167F38;
        if (context->f12C == NULL) {
            context->f12C = node;
            node->f4C = NULL;
        }
        p = context->f12C;
        while (p != NULL) {
            if (node == p)
                return 0;
            if (p->f4C == NULL) {
                p->f4C = node;
                node->f4C = NULL;
                return 0;
            }
            p = p->f4C;
        }
    }
    return 0;
}
