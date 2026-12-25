/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern void assert_fail(void *, s32);
extern void *func_01EF370C(s32);
extern void func_01EFE878(void *, s32, s32);
extern char D_0019DA60[];
/* Allocates a 0x69EC-byte form tag, builds it from the node and returns it through the third
   argument; asserts that the required arguments are given. */
void form_tag_module_create(s32 arg0, s32 node, void **out_tag, s32 arg3, s32 arg4) {
    void *tag;
    if (node == 0 || arg3 == 0 || arg4 == 0) {
        assert_fail(D_0019DA60, 0x1E);
    }
    tag = func_01EF370C(0x69EC);
    func_01EFE878(tag, node, arg4);
    *out_tag = tag;
}
