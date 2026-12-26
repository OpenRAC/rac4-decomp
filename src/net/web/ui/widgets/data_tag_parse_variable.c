/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 xml_node_attribute(s32, void *);
s32 web_set_string(s32, s32);
s32 assert_fail(void *, s32);
extern s32 str_data_tag_cpp[];
extern s32 str_name_9[];
extern s32 str_value_7[];

/* Reads two attributes of the XML node and, when both are present, stores them. Returns 1. */
s32 data_tag_parse_variable(s32 arg0, s32 node) {
    s32 temp_s1;
    s32 temp_v0;

    temp_s1 = xml_node_attribute(node, str_name_9);
    temp_v0 = xml_node_attribute(node, str_value_7);
    if ((temp_s1 != 0) && (temp_v0 != 0)) {
        web_set_string(temp_s1, temp_v0);
    } else {
        assert_fail(str_data_tag_cpp, 0x4B);
    }
    return 1;
}
