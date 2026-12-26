/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct DmeKeyNode { char _p0[4]; struct DmeKeyNode *next; char _p8[8]; s32 id; } DmeKeyNode;
extern DmeKeyNode **dme_key_store;
/* Walks the circular key registry once and returns the node whose ID matches, or null. */
DmeKeyNode *dme_find_key_node(s32 id) {
    DmeKeyNode *node = *dme_key_store;
    if (node != NULL && node->id != id) {
        DmeKeyNode *head = node;
        node = node->next;
        while (1) {
            if (node == head) {
                node = NULL;
            }
            if (node == NULL) {
                break;
            }
            if (node->id == id) {
                break;
            }
            node = node->next;
        }
    }
    return node;
}
