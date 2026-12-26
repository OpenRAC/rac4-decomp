#include "common.h"
#include "names/net.h"

/* Returns the kind word at 0x10 of a download buffer. */
s32 http_memory_sink_get_kind(u8 *sink) {
    return *(s32 *)(sink + 0x10);
}
