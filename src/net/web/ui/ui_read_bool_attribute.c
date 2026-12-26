/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 string_compare_ignore_case(s32, void *);
s32 xml_node_attribute();
extern s32 str_true[];
extern s32 str_false[];

/* Reads a boolean attribute of a markup element by comparing it with two words. Returns 1 when
   the attribute exists; *out is only set when it matches one of them. */
s32 ui_read_bool_attribute(s32 element, s32 attr_name, s32 *out) {
    s32 text;

    text = xml_node_attribute();
    if (text != 0) {
        if (string_compare_ignore_case(text, str_true) == 0) {
            *out = 1;
            return 1;
        }
        if (string_compare_ignore_case(text, str_false) == 0) {
            *out = 0;
        }
        text = 1;
        /* Duplicate return node #6. Try simplifying control flow for better match */
        return text;
    }
    return text;
}
