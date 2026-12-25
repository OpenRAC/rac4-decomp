/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

s32 libc_strcmp(s32, void *);
s32 xml_node_attribute(s32, void *);
s32 xml_node_type(s32);
s32 xml_node_name(s32);
s32 assert_fail(void *, s32);
extern s32 D_0019D998[];
extern s32 D_0019D9B8[];
extern s32 D_0019D9C0[];
extern s32 D_0019D9C8[];

/* Returns whether the XML node is the INPUT element of type checkbox this tag module handles;
   asserts that it is an element. */
s32 checkbox_input_tag_module_matches(s32 arg0, s32 node) {
    s32 temp_s0;
    s32 var_s1;

    if (xml_node_type(node) != 1) {
        assert_fail(D_0019D998, 0x14);
    }
    temp_s0 = xml_node_attribute(node, D_0019D9B8);
    var_s1 = 0;
    if (libc_strcmp(xml_node_name(node), D_0019D9C0) == 0) {
        var_s1 = libc_strcmp(temp_s0, D_0019D9C8) == 0;
    }
    return var_s1;
}
