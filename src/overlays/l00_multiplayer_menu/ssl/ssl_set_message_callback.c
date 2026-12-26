#include "common.h"
#include "names/levels.h"

/* Stores the context's message callback and its argument. */
void ssl_set_message_callback(u8 *ctx, s32 callback, s32 arg) {
    *(s32 *)(ctx + 0xC4) = callback;
    *(s32 *)(ctx + 0xC8) = arg;
}
