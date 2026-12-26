/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

s32 libc_atoi(s8 *);
s8 *xml_node_attribute();
s32 is_decimal_digit(s8);

/* Reads an integer attribute of a markup element into *out. Returns 0 if it is missing or does
   not start with a digit-like character. */
s32 ui_read_int_attribute(s32 element, s32 attr_name, s32 *out) {
    s8 *text;

    text = xml_node_attribute();
    if ((text != NULL) && (is_decimal_digit(*text) != 0)) {
        *out = libc_atoi(text);
        return 1;
    }
    return 0;
}
