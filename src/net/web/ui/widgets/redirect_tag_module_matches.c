/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 str_redirect_tag_module_cpp[];
extern u8 str_redirect[];
extern s32 xml_node_type(s32);
extern void assert_fail(const u8 *, s32);
extern void *xml_node_name(s32);
extern s32 libc_strcmp(void *, const u8 *);

/* Returns whether the XML node is an element named by the string at `str_redirect`; probably the
   type test of one widget factory. */
s32 redirect_tag_module_matches(s32 arg0, s32 node)
{
    if (xml_node_type(node) != 1) {
        assert_fail(str_redirect_tag_module_cpp, 0x14);
    }
    return libc_strcmp(xml_node_name(node), str_redirect) == 0;
}
