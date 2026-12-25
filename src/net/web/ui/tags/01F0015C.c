/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern void assert_fail(void *, s32);
extern void *func_01EF370C(s32);
extern void submit_input_tag_init(void *, s32, s32, s32);
extern char D_0019DB70[];
/* Allocates a 344-byte widget object, constructs it and returns it through out_widget; probably one
   widget factory's create step. Does nothing when a required argument is null. */
void func_01F0015C(s32 arg0, s32 arg1, void **out_widget, s32 arg3, s32 arg4) {
    void *widget;
    if (arg3 == 0 || arg1 == 0) {
        assert_fail(D_0019DB70, 0x1F);
    }
    widget = func_01EF370C(0x158);
    submit_input_tag_init(widget, arg1, arg3, arg4);
    *out_widget = widget;
}
