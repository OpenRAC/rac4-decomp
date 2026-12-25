#include "common.h"
#include "names/net.h"

/* Returns the node's value string, or 0 for a null node. */
s32 xml_node_value(void *node) {
    s32 var_v0;

    var_v0 = 0;
    if (node != NULL) {
        var_v0 = *(s32 *)((u8 *)node + 0x28);
    }
    return var_v0;
}
