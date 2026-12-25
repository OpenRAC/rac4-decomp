#include "common.h"
#include "names/net.h"

/* Returns the handle plus one when it is below 5, otherwise unchanged. */
s32 dme_server_slot(u32 handle) {
    return (handle < 5U) + handle;
}
