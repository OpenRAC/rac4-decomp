/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern u8 D_0019DA60[];
extern u8 D_0019DA78[];
extern s32 xml_node_type(s32);
extern void assert_fail(const u8 *, s32);
extern void *xml_node_name(s32);
extern s32 libc_strcmp(void *, const u8 *);

/* Returns whether the XML node is the FORM element this tag module handles; asserts that it is
   an element. */
s32 form_tag_module_matches(s32 arg0, s32 node)
{
    if (xml_node_type(node) != 1) {
        assert_fail(D_0019DA60, 0x14);
    }
    return libc_strcmp(xml_node_name(node), D_0019DA78) == 0;
}
