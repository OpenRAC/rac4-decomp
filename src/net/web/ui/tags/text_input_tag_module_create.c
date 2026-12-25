/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern s32 func_01EF370C(s32 arg0);
extern void text_input_tag_construct(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void assert_fail(const char *arg0, s32 arg1);
extern s32 D_0019D720[];

/* Allocates a 0x514-byte text input tag, builds it from the node and returns it through the
   third argument; asserts that the required arguments are given. */
void text_input_tag_module_create(s32 unused, s32 node, s32 *out_tag, s32 forms, s32 arg4) {
    s32 tag;

    if (forms == 0) {
        assert_fail((const char *)D_0019D720, 0x1F);
    }
    tag = func_01EF370C(0x514);
    text_input_tag_construct(tag, node, forms, arg4, 0);
    *out_tag = tag;
}
