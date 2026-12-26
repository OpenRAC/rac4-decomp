#include "common.h"
#include "names/net.h"

/* Returns the word at +0x108. */
s32 web_request_get_kind(void *arg0) {
    return *(s32 *)((u8 *)arg0 + 264);
}
