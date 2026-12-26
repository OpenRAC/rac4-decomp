#include "common.h"
#include "names/levels.h"

// Store unused_bits at +0x17; the first time (bit 2 of +0x16 clear) set that bit and count it in +0x0.

typedef struct BerNode {
    u64 content_length;
    char _p8[0x16 - 0x8];
    u8 extra_flags;
    u8 unused_bits;
} BerNode;

/* Sets the unused bits byte of a node; the first time, counts it as one more content byte. */
void ber_node_set_unused_bits(BerNode *node, s32 unused_bits) {
    if ((node->extra_flags & 4) == 0) {
        node->extra_flags |= 4;
        node->content_length++;
    }
    node->unused_bits = unused_bits;
}
