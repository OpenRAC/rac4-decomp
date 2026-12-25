/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 { char _p0[4]; struct Type1 *next; char _p8[8]; s32 id; } Type1;
extern Type1 **dme_key_store;
/* Walks the circular key registry once and returns the node whose ID matches, or null. */
Type1 *dme_find_key_node(s32 id) {
    Type1 *node = *dme_key_store;
    if (node != NULL && node->id != id) {
        Type1 *head = node;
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
