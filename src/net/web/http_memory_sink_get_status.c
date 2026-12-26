#include "common.h"
#include "names/net.h"

/* Returns the HTTP status of a download buffer. */
s32 http_memory_sink_get_status(void *sink) {
    return *(s32 *)((u8 *)sink + 4);
}
