/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

s32 string_compare_ignore_case(s32, void *);
s32 xml_node_attribute();
extern s32 D_0019C6C8[];
extern s32 D_0019C6D0[];

/* Reads a boolean attribute of a markup element by comparing it with two words. Returns 1 when
   the attribute exists; *out is only set when it matches one of them. */
s32 func_01EF30EC(s32 element, s32 attr_name, s32 *out) {
    s32 text;

    text = xml_node_attribute();
    if (text != 0) {
        if (string_compare_ignore_case(text, D_0019C6C8) == 0) {
            *out = 1;
            return 1;
        }
        if (string_compare_ignore_case(text, D_0019C6D0) == 0) {
            *out = 0;
        }
        text = 1;
        /* Duplicate return node #6. Try simplifying control flow for better match */
        return text;
    }
    return text;
}
