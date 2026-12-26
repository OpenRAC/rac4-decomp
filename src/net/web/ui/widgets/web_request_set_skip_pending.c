/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

/* Sets the word at +0x10C to 1. */
void web_request_set_skip_pending(u8 *a0) {
    *(s32*)(a0 + 0x10C) = 1;
}
