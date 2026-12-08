/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_node.h"

typedef struct NetworkNode NetworkNode;
struct NetworkNode {
    NetworkNode *next;
    u8 pad04[0x18];
    s32 f1C;
};

/* Find the first node with state one. */
s32 func_01EE3900(s32 head)
{
    NetworkNode *node = (NetworkNode *)(u32)head;
    if (node != NULL) {
        for (node = node->next; node != NULL; node = node->next) {
            if (node->f1C == 1) {
                return (s32)(u32)node;
            }
        }
    }
    return 0;
}
