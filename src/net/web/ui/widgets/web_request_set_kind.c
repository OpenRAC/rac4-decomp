#include "common.h"
#include "names/net.h"

/* Sets the word at +0x108. */
void web_request_set_kind(void *arg0, s32 value) {
    *(s32 *)((u8 *)arg0 + 264) = value;
}
