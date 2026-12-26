/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct KeyNode { struct KeyNode *prev; struct KeyNode *next; char _p8[8]; u32 id; } KeyNode;
typedef struct { KeyNode *head; } List_4;
extern List_4 *dme_key_store;
extern void rt_destroy_key_node(u32, KeyNode *);
/* Removes key nodes from the registry by group: id -1 removes the node -1, 0x80000000 the
   negative ids and 0 the non-negative ids. */
void rt_clear_key_group(u32 selector) {
    KeyNode *node = dme_key_store->head;
    u32 node_id;
    while (node != 0) {
        node_id = node->id;
        if ((selector == 0xFFFFFFFF && node_id == selector) || (selector == 0x80000000 && node_id == (node_id & 0x7FFFFFFF) + selector)
            || (selector == 0 && node_id == (node_id & 0x7FFFFFFF))) {
            rt_destroy_key_node(node_id, node);
            node = dme_key_store->head;
        } else {
            node = node->next;
            if (node == dme_key_store->head) {
                node = 0;
            }
        }
    }
}
