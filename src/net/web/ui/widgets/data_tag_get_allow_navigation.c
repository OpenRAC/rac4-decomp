#include "common.h"
#include "names/net.h"

/* Returns the word at +0xB8. */
s32 data_tag_get_allow_navigation(void *arg0) {
    return *(s32 *)((u8 *)arg0 + 184);
}
