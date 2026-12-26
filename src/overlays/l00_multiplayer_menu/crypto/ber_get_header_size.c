#include "common.h"
#include "names/levels.h"

typedef struct {
    u64 length;
    s32 pad8[2];
    u32 tag;
    u8 flags;
} BerNode;

/* Computes the size of the BER header of a node: the tag bytes (1 to 4 by the tag value) plus
   the length bytes (1 for a value below 0x80, up to 5), or one byte for indefinite length.
   Parameter node is the node. Returns the size. */
s32 ber_get_header_size(BerNode *node) {
    s32 size;
    u32 tag = node->tag;
    s32 length;
    if (tag < 0x1F) {
        size = 1;
    } else if (tag < 0x80) {
        size = 2;
    } else {
        if (tag <= 0x3FFF) size = 3; else size = 4;
    }
    length = (s32)node->length;
    if (node->flags & 2) {
        size += 1;
    } else if ((u32)length < 0x80) {
        size += 1;
    } else if ((u32)length < 0x100) {
        size += 2;
    } else if ((u32)length <= 0xFFFF) {
        size += 3;
    } else if ((u32)length <= 0xFFFFFF) {
        size += 4;
    } else {
        size += 5;
    }
    return size;
}
