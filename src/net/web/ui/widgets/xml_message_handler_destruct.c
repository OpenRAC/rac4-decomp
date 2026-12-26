/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

void func_0015DB88(void **);
void web_response_handler_destruct(void **, s32);
extern s32 xml_message_handler_vtable[];

/* Destructor: sets the virtual table `xml_message_handler_vtable` and frees the object when bit 0 of flag is set. */
void xml_message_handler_destruct(void **self, s32 flag) {
    *self = xml_message_handler_vtable;
    web_response_handler_destruct(self, 0);
    if (flag & 1) {
        func_0015DB88(self);
    }
}
