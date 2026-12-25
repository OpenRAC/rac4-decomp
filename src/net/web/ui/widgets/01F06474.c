/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern void assert_fail(void *, s32);
extern void *func_01EF370C(s32);
extern void func_01F04FCC(void *, s32, s32);
extern char D_0019E290[];
/* Allocates a 648-byte widget object, constructs it and returns it through out_widget; probably one
   widget factory's create step. Does nothing when a required argument is null. */
void func_01F06474(s32 arg0, s32 arg1, void **out_widget, s32 arg3, s32 arg4) {
    void *widget;
    if (arg3 == 0 || arg1 == 0) {
        assert_fail(D_0019E290, 0x1A);
    }
    widget = func_01EF370C(0x288);
    func_01F04FCC(widget, arg1, arg4);
    *out_widget = widget;
}
