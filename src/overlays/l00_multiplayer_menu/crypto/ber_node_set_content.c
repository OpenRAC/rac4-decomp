/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
struct Type1 {
    u64 f0;
    s32 f8;
    char _pC[0xA];
    u8 f16;
};

/* Sets the content pointer and length of a node and marks it changed. */
void ber_node_set_content(Type1 *node, s32 content, s64 length) {
    node->f8 = content;
    node->f0 = (u64) ((u64) (length << 0x20) >> 0x20);
    node->f16 = (u8) (node->f16 | 8);
}
