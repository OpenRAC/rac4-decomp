/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strcmp(void *, const u8 *);
extern s32 xml_node_attribute(s32, void *);
extern void data_tag_module_parse_type(void *, s32, u8 *, s32 *);
extern void assert_fail(const char *, s32);
extern u8 str_data_tag_module_cpp[];
extern u8 str_data_type_2[];
extern u8 str_name_10[];
extern u8 str_value_8[];
extern u8 str_login_encrypted_uri[];

/* Looks up two entries for node and reports to the log unless both are found and the status is 1. */
void data_tag_module_handle_node(void *arg0, s32 node) {
    s32 sp0;
    s32 temp_s1;
    s32 temp_v0;

    data_tag_module_parse_type(arg0, node, str_data_type_2, &sp0);
    if (sp0 == 1) {
        temp_s1 = xml_node_attribute(node, str_name_10);
        temp_v0 = xml_node_attribute(node, str_value_8);
        if ((temp_s1 != 0) && (temp_v0 != 0)) {
            libc_strcmp(str_login_encrypted_uri, (const u8 *) temp_s1);
            return;
        }
        assert_fail(str_data_tag_module_cpp, 0x42);
    }
}
