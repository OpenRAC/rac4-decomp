#include "common.h"
#include "names/game.h"

extern s32 crypto_ctx_check_method(void *, s32);

/* Checks the context's method kind, then its ready bit (bit 0 at 0x2C). Returns 0, 0x202 when
   not ready, or the method check's error. */
s32 crypto_ctx_check_ready(void *context, s32 method_kind) {
    s32 result;

    result = crypto_ctx_check_method(context, method_kind);
    if (result != 0) {
        return result;
    }
    result = (*(s32 *)((u8 *)context + 0x2C) & 1) ? 0 : 0x202;
    return result;
}
