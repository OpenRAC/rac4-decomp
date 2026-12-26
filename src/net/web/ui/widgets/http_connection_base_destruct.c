/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 func_0015DB88(s32);
extern s32 http_connection_base_vtable[];

/* Destructor: sets the virtual table `http_connection_base_vtable` and frees the object when bit 0 of flag is set. */
void http_connection_base_destruct(void **self, s32 flag) {
    s32 temp_a1;

    temp_a1 = flag & 1;
    *self = http_connection_base_vtable;
    if (temp_a1 != 0) {
        func_0015DB88(self);
    }
}
