#include "common.h"
#include "names/net.h"

/* Returns the word at +0x11C. */
s32 web_request_get_callback(void *arg0) {
    return *(s32 *)((u8 *)arg0 + 284);
}
