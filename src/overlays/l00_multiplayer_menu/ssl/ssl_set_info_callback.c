#include "common.h"
#include "names/levels.h"

/* Stores the context's info callback. */
void ssl_set_info_callback(void *ctx, s32 callback) {
    *(s32 *)((u8 *)ctx + 192) = callback;
}
