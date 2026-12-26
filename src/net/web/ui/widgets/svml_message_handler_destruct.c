/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

void func_0015DB88(void **);
void web_response_handler_destruct(void **, s32);
extern s32 D_00170EF0[];

/* Destructor: sets the virtual table D_00170EF0 and frees the object when bit 0 of flag is set. */
void svml_message_handler_destruct(void **self, s32 flag) {
    *self = D_00170EF0;
    web_response_handler_destruct(self, 0);
    if (flag & 1) {
        func_0015DB88(self);
    }
}
