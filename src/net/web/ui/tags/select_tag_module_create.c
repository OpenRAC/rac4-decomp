/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern void assert_fail(void *, s32);
extern void *func_01EF370C(s32);
extern void func_01EF748C(void *, s32, s32, s32);
extern char D_0019D050[];
/* Allocates a 0xF4-byte select tag, builds it from the node and returns it through the third
   argument; asserts that the required arguments are given. */
void select_tag_module_create(s32 arg0, s32 node, void **out_tag, s32 forms, s32 arg4) {
    void *tag;
    if (forms == 0 || node == 0) {
        assert_fail(D_0019D050, 0x1B);
    }
    tag = func_01EF370C(0xF4);
    func_01EF748C(tag, node, forms, arg4);
    *out_tag = tag;
}
