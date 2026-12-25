/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Node_14 { struct Node_14 *f0; struct Node_14 *next; char _p8[8]; u32 id; } Node_14;
typedef struct { Node_14 *head; } List_4;
extern List_4 *dme_key_store;
extern void func_01EB3CE0(u32, Node_14 *);
/* Removes key nodes from the registry by group: id -1 removes the node -1, 0x80000000 the
   negative ids and 0 the non-negative ids. */
void rt_clear_key_group(u32 selector) {
    Node_14 *node = dme_key_store->head;
    u32 node_id;
    while (node != 0) {
        node_id = node->id;
        if ((selector == 0xFFFFFFFF && node_id == selector) || (selector == 0x80000000 && node_id == (node_id & 0x7FFFFFFF) + selector)
            || (selector == 0 && node_id == (node_id & 0x7FFFFFFF))) {
            func_01EB3CE0(node_id, node);
            node = dme_key_store->head;
        } else {
            node = node->next;
            if (node == dme_key_store->head) {
                node = 0;
            }
        }
    }
}
