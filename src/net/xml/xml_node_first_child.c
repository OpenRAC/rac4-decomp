#include "common.h"
#include "names/net.h"

/* Returns the node's first child, or 0 for a null node. */
s32 xml_node_first_child(void *node) {
    s32 var_v0;

    var_v0 = 0;
    if (node != NULL) {
        var_v0 = *(s32 *)((u8 *)node + 0x8);
    }
    return var_v0;
}
