/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern void assert_fail(void *, s32);
extern void *func_01EF370C(s32);
extern void func_01F0C1F8(void *, s32, s32);
extern char D_0019E8E8[];
/* Creates a 0xB4-byte widget from an XML element and returns it through `out_widget`. */
void func_01F0C308(s32 arg0, s32 node, void **out_widget, s32 arg3, s32 arg4) {
    void *widget;
    if (node == 0 || arg3 == 0 || arg4 == 0) {
        assert_fail(D_0019E8E8, 0x1B);
    }
    widget = func_01EF370C(0xB4);
    func_01F0C1F8(widget, node, arg4);
    *out_widget = widget;
}
