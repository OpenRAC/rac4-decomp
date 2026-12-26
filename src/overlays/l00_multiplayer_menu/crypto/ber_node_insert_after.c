#include "common.h"
#include "names/levels.h"

// Link node after previous: copy +0x18 (marking it with bit 3 of +0x16) and +0x1C, then set arg0's +0x1C to node.

typedef struct BerNode {
    char _p0[0x16];
    u8 flags;
    char _p17[0x18 - 0x17];
    struct BerNode *parent;
    struct BerNode *next_sibling;
} BerNode;

/* Links a node after another as its next sibling, with the same parent. */
void ber_node_insert_after(BerNode *previous, BerNode *node) {
    BerNode *parent = previous->parent;

    node->parent = parent;
    if (parent != 0) {
        parent->flags |= 8;
    }
    node->next_sibling = previous->next_sibling;
    previous->next_sibling = node;
}
