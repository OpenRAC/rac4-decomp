/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strcmp(void *, const u8 *);
extern s32 xml_node_attribute(s32, void *);
extern void **form_tag_module_get(void);
extern void assert_fail(const char *, s32);
extern s32 str_submit_input_tag_cpp[];
extern s32 str_name_7[];

// Searches the list widgets for an entry that matches node through the table from `form_tag_module_get`; returns the entry or NULL.
void *submit_input_tag_find_form(s32 arg0, s32 node, void **widgets) {
    void **temp_v0;
    void **var_s1;
    void *temp_v0_3;
    s32 wanted;
    s32 temp_v0_4;
    void *temp_v0_6;
    s32 i;

    var_s1 = widgets;
    if (node == 0) {
        assert_fail((const char *)str_submit_input_tag_cpp, 0xA9);
    }
    if (var_s1 == NULL) {
        assert_fail((const char *)str_submit_input_tag_cpp, 0xAA);
    }
    temp_v0 = form_tag_module_get();
    if (((s32 (*)(void **, s32))((s32 *)*temp_v0)[6])(temp_v0, node) == 0) {
        assert_fail((const char *)str_submit_input_tag_cpp, 0xB2);
    }
    wanted = xml_node_attribute(node, str_name_7);
    if (wanted == 0) {
        assert_fail((const char *)str_submit_input_tag_cpp, 0xB8);
    }
    i = 0;
    do {
        temp_v0_3 = *var_s1;
        if (temp_v0_3 != NULL) {
            temp_v0_6 = *(void **)((u8 *)temp_v0_3 + 0xB0);
            temp_v0_6 = *(void **)((u8 *)temp_v0_6 + 0x3C);
            temp_v0_4 = ((s32 (*)(void *))temp_v0_6)(temp_v0_3);
            if (temp_v0_4 == 0) {
                assert_fail((const char *)str_submit_input_tag_cpp, 0xBF);
            }
            if (libc_strcmp((void *)temp_v0_4, (const u8 *)wanted) == 0) {
                return *var_s1;
            }
        }
        i += 1;
        var_s1++;
    } while (i < 0x100);
    return NULL;
}
