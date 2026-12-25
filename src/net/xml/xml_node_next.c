#include "common.h"
#include "names/net.h"

/* Returns the node's next sibling, or 0 for a null node. */
s32 xml_node_next(s32 *node) {
    s32 var_v0;

    var_v0 = 0;
    if (node != NULL) {
        var_v0 = *node;
    }
    return var_v0;
}
