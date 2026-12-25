#include "common.h"
#include "names/net.h"

/* Returns the node's type (1 element, 2 attribute, 3 text), or 0 for a null node. */
s32 xml_node_type(void *node) {
    s32 var_v0;

    var_v0 = 0;
    if (node != NULL) {
        var_v0 = *(s32 *)((u8 *)node + 0x1C);
    }
    return var_v0;
}
