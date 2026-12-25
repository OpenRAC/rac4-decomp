/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
#include "common.h"
#include "names/pal/levels.h"




/* Links a node as the first child of another if that one is constructed. Returns 0 or 4. */
s32 ber_node_add_child(u8 *parent, u8 *node) {
    unsigned long w = *(unsigned long *)(parent + 0x10);
    unsigned long mask = 0x9000;
    mask <<= 22;
    if (w & mask) {
        *(u8 **)(node + 0x18) = parent;
        *(u32 *)(node + 0x1C) = *(u32 *)(parent + 0x20);
        *(u8 **)(parent + 0x20) = node;
        parent[0x16] |= 8;
        return 0;
    }
    return 4;
}

