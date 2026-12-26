/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 xml_node_attribute();
extern s32 is_hex_digit(s32);
extern s64 libc_strtol(s32, s32, s32);
extern void assert_fail(const char *, s32);
extern char str_tag_utils_cpp[];

/* Reads a '#' followed by hex digits attribute, probably a color, into *out. Returns 0 if it is
   missing; asserts if it is malformed. */
s32 ui_read_color_attribute(s32 element, s32 attr_name, s32 *out)
{
    void *text = (void *)xml_node_attribute();

    if (text != 0) {
        if (*(s8 *)text == 0x23 && is_hex_digit(*(s8 *)((char *)text + 1)) != 0) {
            *out = (s32)libc_strtol((s32)text + 1, 0, 0x10);
            return 1;
        }
        assert_fail(str_tag_utils_cpp, 0xF1);
    }
    return 0;
}
