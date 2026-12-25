/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct Node {
    struct Node *f0;
    struct Node *f4;
    struct Node *f8;
    struct Node *fC;
    s32 f10;
    s32 f14;
    struct Node *f18;
    s32 f1C;
    s32 f20;
} Node;

extern Node *xml_node_create(s32 a, s32 pool);

// Allocates a node with arg's pool and appends it to the list in arg0 (head f8, tail fC).
Node *xml_node_add_child(Node *parent, s32 name) {
    Node *node;
    Node *t;

    if (parent == 0) {
        return 0;
    }
    node = xml_node_create(name, parent->f20);
    if (node == 0) {
        return node;
    }
    node->f18 = parent;
    t = parent->f8;
    if (t == 0) {
        parent->f8 = node;
    }
    t = parent->fC;
    if (t != 0) {
        t->f0 = node;
        node->f4 = parent->fC;
    }
    parent->fC = node;
    return node;
}
