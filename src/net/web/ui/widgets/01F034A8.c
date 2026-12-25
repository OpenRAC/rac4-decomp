/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern void assert_fail(void *, s32);
extern void *func_01EF370C(s32);
extern void func_01F007EC(void *, s32, s32);
extern char D_0019DEF8[];
/* Allocates a 388-byte widget object, constructs it and returns it through out_widget; probably one
   widget factory's create step. Does nothing when a required argument is null. */
void func_01F034A8(s32 arg0, s32 arg1, void **out_widget, s32 arg3, s32 arg4) {
    void *widget;
    if (arg1 == 0 || arg3 == 0 || arg4 == 0) {
        assert_fail(D_0019DEF8, 0x1B);
    }
    widget = func_01EF370C(0x184);
    func_01F007EC(widget, arg1, arg4);
    *out_widget = widget;
}
