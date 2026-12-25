/* cflags: @ee296 -O2 -G0 -fno-gcse */
#include "net_transfer_record.h"
#include "names/resident_data.h"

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
        context = (Context *)net_object_context;
        p = context->f12C;
        if (p == NULL) {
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
