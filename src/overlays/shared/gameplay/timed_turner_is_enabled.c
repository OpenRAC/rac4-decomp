/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 timed_turner_is_disabled();

/* Returns the inverse of `timed_turner_is_disabled`'s answer. */
s32 timed_turner_is_enabled(void) {
    return (timed_turner_is_disabled() ^ 1) & 0xFF;
}
