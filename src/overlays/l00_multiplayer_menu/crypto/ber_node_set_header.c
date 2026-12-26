#include "common.h"
#include "names/levels.h"

// Set the flag byte +0x14 from tag_class/flags (plus 0x20 for types 0x10-0x11), mark +0x16 and store tag at +0x10.

typedef struct BerNode {
    char _p0[0x10];
    s32 tag;
    u8 identifier_bits;
    char _p15[0x16 - 0x15];
    u8 flags;
} BerNode;

/* Sets a node tag, class and flags (adding the constructed bit for SEQUENCE and SET) and marks
   it changed. */
void ber_node_set_header(BerNode *node, s32 tag_class, s32 tag, s32 flags) {
    s32 hi = tag_class & 0xC0;
    s32 v = hi | (flags & 0x2F);

    node->identifier_bits = v;
    node->flags |= 8;
    if (hi == 0 && (u32)(tag - 0x10) < 2) {
        node->identifier_bits = v | 0x20;
    }
    node->tag = tag;
}
