/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 func_0015DB88(s32);
extern s32 web_input_interface_vtable[];

/* Destructor: resets the method table and frees the object when bit 0 of `flags` is set. */
void web_input_interface_destruct(void **object, s32 flags) {
    s32 temp_a1;

    temp_a1 = flags & 1;
    *object = web_input_interface_vtable;
    if (temp_a1 != 0) {
        func_0015DB88(object);
    }
}
