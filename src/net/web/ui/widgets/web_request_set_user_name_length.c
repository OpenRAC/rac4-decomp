#include "common.h"
#include "names/net.h"

/* Sets the word at +0x120. */
void web_request_set_user_name_length(void *arg0, s32 value) {
    *(s32 *)((u8 *)arg0 + 288) = value;
}
