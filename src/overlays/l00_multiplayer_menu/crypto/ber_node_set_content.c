/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct BerNode BerNode;
struct BerNode {
    u64 length;
    s32 content;
    char _pC[0xA];
    u8 flags;
};

/* Sets the content pointer and length of a node and marks it changed. */
void ber_node_set_content(BerNode *node, s32 content, s64 length) {
    node->content = content;
    node->length = (u64) ((u64) (length << 0x20) >> 0x20);
    node->flags = (u8) (node->flags | 8);
}
