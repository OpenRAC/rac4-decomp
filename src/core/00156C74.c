/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

s32 func_01EF3690(s32);
extern s32 D_0016FF28[];

/* C++ destructor: points the object's vtable at offset 0 back at D_0016FF28 and, when bit 0 of
   flags is set, frees the object with func_01EF3690. */
void func_00156C74(void **object, s32 flags) {
    s32 should_free;

    should_free = flags & 1;
    *object = D_0016FF28;
    if (should_free != 0) {
        func_01EF3690(object);
    }
}
