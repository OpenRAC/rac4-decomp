#include "common.h"
#include "names/net.h"

/* Returns the word at +0x10C. */
s32 web_request_get_skip_pending(void *arg0) {
    return *(s32 *)((u8 *)arg0 + 268);
}
