#include "common.h"
#include "names/levels.h"

// Store unused_bits at +0x17; the first time (bit 2 of +0x16 clear) set that bit and count it in +0x0.

typedef struct Type1 {
    u64 f0;
    char _p8[0x16 - 0x8];
    u8 f16;
    u8 f17;
} Type1;

/* Sets the unused bits byte of a node; the first time, counts it as one more content byte. */
void ber_node_set_unused_bits(Type1 *node, s32 unused_bits) {
    if ((node->f16 & 4) == 0) {
        node->f16 |= 4;
        node->f0++;
    }
    node->f17 = unused_bits;
}
