/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 string_compare_ignore_case(s8 *arg0, s8 *arg1);
extern s32 xml_node_attribute(s32,void *);
extern void assert_fail(const char *, s32);
extern char str_tag_utils_cpp[];
extern char str_center[];
extern char str_left[];
extern char str_right[];

/* Reads an attribute that takes one of three words, storing 1, 0 or 2. Returns 0 if it is
   missing; asserts and returns 0 on any other word. */
s32 ui_read_mode_attribute(s32 element, s32 attr_name, s32 *out) {
    s8 *text;

    text = (s8 *)xml_node_attribute(element, (void *)attr_name);
    if (text != 0) {
        if (string_compare_ignore_case(text, str_center) == 0) {
            *out = 1;
            return 1;
        }
        if (string_compare_ignore_case(text, str_left) == 0) {
            *out = 0;
        } else if (string_compare_ignore_case(text, str_right) == 0) {
            *out = 2;
        } else {
            assert_fail(str_tag_utils_cpp, 0xCD);
            return 0;
        }
        return 1;
    }
    return 0;
}
