#include "common.h"
#include "names/levels.h"

// Link node after previous: copy +0x18 (marking it with bit 3 of +0x16) and +0x1C, then set arg0's +0x1C to node.

typedef struct Type1 {
    char _p0[0x16];
    u8 f16;
    char _p17[0x18 - 0x17];
    struct Type1 *f18;
    struct Type1 *f1C;
} Type1;

/* Links a node after another as its next sibling, with the same parent. */
void ber_node_insert_after(Type1 *previous, Type1 *node) {
    Type1 *parent = previous->f18;

    node->f18 = parent;
    if (parent != 0) {
        parent->f16 |= 8;
    }
    node->f1C = previous->f1C;
    previous->f1C = node;
}
