/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"

s32 dme_set_handler(s32, s32, void *);
extern s32 net_slot_on_message;

/* Installs `net_slot_on_message` through `dme_set_handler` with the values 0x22 and 4. Returns 0 or -1. */
s32 net_slot_install_message_handler(void) {
    return (dme_set_handler(0x22, 4, &net_slot_on_message) == 0) ? 0 : -1;
}
