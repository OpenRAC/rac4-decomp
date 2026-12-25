#include "common.h"
#include "names/net.h"

/* Returns 1 if the node has a child, else 0. */
s32 xml_node_has_children(void *node) {
    if (node != NULL) {
        if (*(s32 *)((u8 *)node + 0x8) != 0) {
            return 1;
        }
    }
    return 0;
}
