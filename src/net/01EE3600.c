/* cflags: @ee296 -O2 -G0 */
#include "common.h"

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

extern Node *func_01EE3570(s32 a, s32 pool);

// Allocates a node with arg's pool and appends it to the list in arg0 (head f8, tail fC).
Node *func_01EE3600(Node *list, s32 arg) {
    Node *node;
    Node *t;

    if (list == 0) {
        return 0;
    }
    node = func_01EE3570(arg, list->f20);
    if (node == 0) {
        return node;
    }
    node->f18 = list;
    t = list->f8;
    if (t == 0) {
        list->f8 = node;
    }
    t = list->fC;
    if (t != 0) {
        t->f0 = node;
        node->f4 = list->fC;
    }
    list->fC = node;
    return node;
}
