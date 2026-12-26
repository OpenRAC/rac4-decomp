#include "common.h"
#include "names/net.h"

/* Sets the word at +0x110. */
void web_request_set_tag_id(void *arg0, s32 value) {
    *(s32 *)((u8 *)arg0 + 272) = value;
}
