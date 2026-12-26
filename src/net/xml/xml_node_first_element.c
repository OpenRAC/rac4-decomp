/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_node.h"
#include "names/net.h"

typedef struct NetworkNode NetworkNode;
struct NetworkNode {
    NetworkNode *next;
    u8 pad04[0x18];
    s32 node_type;
};

/* Returns the first child of the node that is an element, or 0. */
s32 xml_node_first_element(s32 element)
{
    NetworkNode *node = (NetworkNode *)(u32)element;
    if (node != NULL) {
        for (node = node->next; node != NULL; node = node->next) {
            if (node->node_type == 1) {
                return (s32)(u32)node;
            }
        }
    }
    return 0;
}
