/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

s32 ui_tag_module_free(s32);
extern s32 D_0016FF28[];

/* C++ destructor: points the object's vtable at offset 0 back at D_0016FF28 and, when bit 0 of
   flags is set, frees the object with `ui_tag_module_free`. */
void password_input_tag_module_destructor(void **object, s32 flags) {
    s32 should_free;

    should_free = flags & 1;
    *object = D_0016FF28;
    if (should_free != 0) {
        ui_tag_module_free(object);
    }
}
