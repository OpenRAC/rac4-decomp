/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 urischeme_mgr_find_handler();

/* Returns whether `urischeme_mgr_find_handler` returns non-zero. */
s32 urischeme_mgr_has_handler(void) {
    return urischeme_mgr_find_handler() != 0;
}
