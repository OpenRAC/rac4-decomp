/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern u8 D_0019E3C8[];
extern u8 D_0019E3E0[];
extern s32 xml_node_type(s32);
extern void assert_fail(const u8 *, s32);
extern void *xml_node_name(s32);
extern s32 libc_strcmp(void *, const u8 *);

/* Returns whether the XML node is an element named by the string at D_0019E3E0; probably the
   type test of one widget factory. */
s32 func_01F07798(s32 arg0, s32 node)
{
    if (xml_node_type(node) != 1) {
        assert_fail(D_0019E3C8, 0x2A);
    }
    return libc_strcmp(xml_node_name(node), D_0019E3E0) == 0;
}
