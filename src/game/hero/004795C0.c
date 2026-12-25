/* cflags: -mno-split-addresses */
#include "common.h"

extern void func_004795E0(u8 *, f32 *, f32 *, f32, f32, f32);

/* Calls func_004795E0 on the object's data at +0x10, passing the other arguments through. */
void func_004795C0(u8 *arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 arg4, f32 arg5) {
    func_004795E0(arg0 + 0x10, arg1, arg2, arg3, arg4, arg5);
}
