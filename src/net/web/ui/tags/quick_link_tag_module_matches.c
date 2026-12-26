/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 str_quick_link_tag_module_cpp[];
extern u8 str_quicklink[];
extern s32 xml_node_type(s32);
extern void assert_fail(const u8 *, s32);
extern void *xml_node_name(s32);
extern s32 libc_strcmp(void *, const u8 *);

/* Factory test: returns whether the markup element has this widget type's tag name, asserting
   that it is an element. */
s32 quick_link_tag_module_matches(s32 arg0, s32 element)
{
    if (xml_node_type(element) != 1) {
        assert_fail(str_quick_link_tag_module_cpp, 0x14);
    }
    return libc_strcmp(xml_node_name(element), str_quicklink) == 0;
}
