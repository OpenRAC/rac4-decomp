#include "common.h"
#include "names/net.h"

/* Returns the node's parent, or 0 for a null node. */
s32 xml_node_parent(s32 *node) {
    s32 var_v0;

    var_v0 = 0;
    if (node != NULL) {
        var_v0 = node[6];
    }
    return var_v0;
}
