/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 libc_strcmp(s32, void *);
s32 xml_node_attribute(s32, void *);
s32 xml_node_type(s32);
s32 xml_node_name(s32);
s32 assert_fail(void *, s32);
extern s32 str_submit_input_tag_module_cpp[];
extern s32 str_type_6[];
extern s32 str_input_5[];
extern s32 str_submit_2[];

/* Returns whether the XML node is an element named by the string at `str_input_5` whose attribute
   matches the one at `str_submit_2`; probably the type test of a widget factory. */
s32 submit_input_tag_module_matches(s32 arg0, s32 node) {
    s32 value;
    s32 matches;

    if (xml_node_type(node) != 1) {
        assert_fail(str_submit_input_tag_module_cpp, 0x14);
    }
    value = xml_node_attribute(node, str_type_6);
    matches = 0;
    if (libc_strcmp(xml_node_name(node), str_input_5) == 0) {
        matches = libc_strcmp(value, str_submit_2) == 0;
    }
    return matches;
}
