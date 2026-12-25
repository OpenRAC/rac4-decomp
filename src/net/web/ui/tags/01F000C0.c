/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

s32 libc_strcmp(s32, void *);
s32 xml_node_attribute(s32, void *);
s32 xml_node_type(s32);
s32 xml_node_name(s32);
s32 assert_fail(void *, s32);
extern s32 D_0019DB70[];
extern s32 D_0019DB90[];
extern s32 D_0019DB98[];
extern s32 D_0019DBA0[];

/* Returns whether the XML node is an element named by the string at D_0019DB98 whose attribute
   matches the one at D_0019DBA0; probably the type test of a widget factory. */
s32 func_01F000C0(s32 arg0, s32 node) {
    s32 value;
    s32 matches;

    if (xml_node_type(node) != 1) {
        assert_fail(D_0019DB70, 0x14);
    }
    value = xml_node_attribute(node, D_0019DB90);
    matches = 0;
    if (libc_strcmp(xml_node_name(node), D_0019DB98) == 0) {
        matches = libc_strcmp(value, D_0019DBA0) == 0;
    }
    return matches;
}
