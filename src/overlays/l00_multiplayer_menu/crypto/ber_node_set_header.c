#include "common.h"
#include "names/levels.h"

// Set the flag byte +0x14 from tag_class/flags (plus 0x20 for types 0x10-0x11), mark +0x16 and store tag at +0x10.

typedef struct Type1 {
    char _p0[0x10];
    s32 f10;
    u8 f14;
    char _p15[0x16 - 0x15];
    u8 f16;
} Type1;

/* Sets a node tag, class and flags (adding the constructed bit for SEQUENCE and SET) and marks
   it changed. */
void ber_node_set_header(Type1 *node, s32 tag_class, s32 tag, s32 flags) {
    s32 hi = tag_class & 0xC0;
    s32 v = hi | (flags & 0x2F);

    node->f14 = v;
    node->f16 |= 8;
    if (hi == 0 && (u32)(tag - 0x10) < 2) {
        node->f14 = v | 0x20;
    }
    node->f10 = tag;
}
