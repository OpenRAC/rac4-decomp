/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern void assert_fail(void *, s32);
extern void *func_01EF370C(s32);
extern void func_01EF612C(void *, s32, s32);
extern char D_0019CC30[];
/* Factory creation: allocates a 0xD0-byte widget, constructs it from the element and stores it
   through the third argument. */
void func_01EF6B68(s32 arg0, s32 element, void **out_widget, s32 parent, s32 context) {
    void *widget;
    if (element == 0 || parent == 0) {
        assert_fail(D_0019CC30, 0x1B);
    }
    widget = func_01EF370C(0xD0);
    func_01EF612C(widget, element, context);
    *out_widget = widget;
}
