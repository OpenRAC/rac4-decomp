/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern f64 libc_atof(s8 *a0);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern s32 is_decimal_digit(s32 arg0);

/* Reads a numeric attribute of a markup element into *out as a float. Returns 0 if it is
   missing or not a number. */
s32 ui_read_float_attribute(void *element, const u8 *attr_name, f32 *out) {
    s8 *text;

    text = (s8 *)xml_node_attribute(element, attr_name);
    if (text != 0 && is_decimal_digit(*text) != 0) {
        *out = libc_atof(text);
        return 1;
    }
    return 0;
}
