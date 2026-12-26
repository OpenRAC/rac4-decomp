/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct XmlNode {
    struct XmlNode *next_sibling;
    struct XmlNode *prev_sibling;
    struct XmlNode *first_child;
    struct XmlNode *last_child;
    s32 f10;
    s32 f14;
    struct XmlNode *parent;
    s32 f1C;
    s32 pool;
} XmlNode;

extern XmlNode *xml_node_create(s32 a, s32 pool);

// Allocates a node with arg's pool and appends it to the list in arg0 (head f8, tail fC).
XmlNode *xml_node_add_child(XmlNode *parent, s32 name) {
    XmlNode *node;
    XmlNode *t;

    if (parent == 0) {
        return 0;
    }
    node = xml_node_create(name, parent->pool);
    if (node == 0) {
        return node;
    }
    node->parent = parent;
    t = parent->first_child;
    if (t == 0) {
        parent->first_child = node;
    }
    t = parent->last_child;
    if (t != 0) {
        t->next_sibling = node;
        node->prev_sibling = parent->last_child;
    }
    parent->last_child = node;
    return node;
}
