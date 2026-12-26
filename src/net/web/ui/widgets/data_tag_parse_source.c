/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct DataTag {
    u8 pad0[0xB8];
    s32 unkB8;
} DataTag;

extern s32 string_compare_ignore_case(s32, char *);
extern s32 xml_node_attribute(s32, char *);
extern void web_manager_add_form_field(s32, s32);
extern void assert_fail(char *, s32);
extern char str_data_tag_cpp[];
extern char str_name_9[];
extern char str_src_2[];
extern char str_allow_navigation[];
extern char str_false_7[];
extern char str_true_6[];

/* Reads two required attributes of the XML node and an optional third that selects 0 or 1 for
   +0xB8. Returns 0 when one is missing or unrecognized. */
s32 data_tag_parse_source(DataTag *self, s32 node) {
    s32 a;
    s32 b;
    s32 v;

    a = xml_node_attribute(node, str_name_9);
    b = xml_node_attribute(node, str_src_2);
    if (a != 0 && b != 0) {
        web_manager_add_form_field(a, b);
    } else {
        assert_fail(str_data_tag_cpp, 0x6C);
        return 0;
    }
    v = xml_node_attribute(node, str_allow_navigation);
    if (v != 0) {
        if (string_compare_ignore_case(v, str_false_7) == 0) {
            self->unkB8 = 0;
        } else if (string_compare_ignore_case(v, str_true_6) == 0) {
            self->unkB8 = 1;
        } else {
            assert_fail(str_data_tag_cpp, 0x7F);
            return 0;
        }
    }
    return 1;
}
