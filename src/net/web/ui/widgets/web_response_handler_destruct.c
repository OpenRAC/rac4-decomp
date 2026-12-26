/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 func_0015DB88(s32);
extern s32 web_response_handler_vtable[];

/* Destructor: sets the virtual table `web_response_handler_vtable` and frees the object when bit 0 of flag is set. */
void web_response_handler_destruct(void **self, s32 flag) {
    s32 temp_a1;

    temp_a1 = flag & 1;
    *self = web_response_handler_vtable;
    if (temp_a1 != 0) {
        func_0015DB88(self);
    }
}
