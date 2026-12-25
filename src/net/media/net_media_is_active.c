/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 net_media_get_session();

/* Returns 1 when there is an active media session, else 0. */
s32 net_media_is_active(void) {
    return net_media_get_session() != 0;
}
