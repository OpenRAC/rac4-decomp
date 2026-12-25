/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 xml_node_attribute(s32, void *);
s32 func_01EEFA80(s32, s32);
s32 assert_fail(void *, s32);
extern s32 D_0019E090[];
extern s32 D_0019E0A0[];
extern s32 D_0019E0A8[];

/* Reads two attributes of the XML node and, when both are present, stores them. Returns 1. */
s32 func_01F0471C(s32 arg0, s32 node) {
    s32 temp_s1;
    s32 temp_v0;

    temp_s1 = xml_node_attribute(node, D_0019E0A0);
    temp_v0 = xml_node_attribute(node, D_0019E0A8);
    if ((temp_s1 != 0) && (temp_v0 != 0)) {
        func_01EEFA80(temp_s1, temp_v0);
    } else {
        assert_fail(D_0019E090, 0x4B);
    }
    return 1;
}
