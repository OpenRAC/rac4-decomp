/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 dme_allocate_handler_id();

/* Registers a handler and writes its new ID. Returns 0 on success, 0x1E on failure. */
s32 dme_add_handler(void) {
    return (dme_allocate_handler_id() == 0) ? 0 : 0x1E;
}
