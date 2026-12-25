/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern u8 D_0019CA08[];
extern u8 D_0019CA20[];
extern s32 xml_node_type(s32);
extern void assert_fail(const u8 *, s32);
extern void *xml_node_name(s32);
extern s32 libc_strcmp(void *, const u8 *);

/* Factory test: returns whether the markup element has this widget type's tag name, asserting
   that it is an element. */
s32 func_01EF5F88(s32 arg0, s32 element)
{
    if (xml_node_type(element) != 1) {
        assert_fail(D_0019CA08, 0x15);
    }
    return libc_strcmp(xml_node_name(element), D_0019CA20) == 0;
}
