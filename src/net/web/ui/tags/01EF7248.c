/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern void assert_fail(void *, s32);
extern void *func_01EF370C(s32);
extern void func_01EF6E5C(void *, s32, s32);
extern char D_0019CEC0[];
/* Factory creation: allocates a 0xC0-byte widget, constructs it from the element and stores it
   through the third argument. */
void func_01EF7248(s32 arg0, s32 element, void **out_widget, s32 parent, s32 context) {
    void *widget;
    if (parent == 0 || element == 0) {
        assert_fail(D_0019CEC0, 0x1A);
    }
    widget = func_01EF370C(0xC0);
    func_01EF6E5C(widget, element, context);
    *out_widget = widget;
}
