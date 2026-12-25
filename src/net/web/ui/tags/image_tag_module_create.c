/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern void assert_fail(void *, s32);
extern void *func_01EF370C(s32);
extern void image_tag_init(void *, s32, s32);
extern char D_0019D070[];
/* Allocates a 0x170-byte image tag, builds it from the node and returns it through the third
   argument; asserts that the required arguments are given. */
void image_tag_module_create(s32 arg0, s32 node, void **out_tag, s32 arg3, s32 arg4) {
    void *tag;
    if (arg3 == 0 || node == 0) {
        assert_fail(D_0019D070, 0x20);
    }
    tag = func_01EF370C(0x170);
    image_tag_init(tag, node, arg4);
    *out_tag = tag;
}
