/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

extern s32 ssl_dispatch_store_verify(void *entry, s32 value);

/* Stores the context's verify mode and callback, and passes the callback to its certificate
   store when there is one. */
void ssl_ctx_set_verify(u8 *obj, s32 kind, s32 value) {
    void *entry = *(void **)(obj + 0x18);

    *(s32 *)(obj + 0xAC) = kind;
    *(s32 *)(obj + 0xB0) = value;
    if (entry != NULL) {
        ssl_dispatch_store_verify(entry, value);
    }
}

extern void ssl2_return_error(u8 *obj);

/* When +0xD4 is clear, record the value and tail-call the helper. */
void ssl2_send_error(u8 *obj, s32 value) {
    if (*(s32 *)(obj + 0xD4) != 0) {
        return;
    }
    *(s32 *)(obj + 0xD8) = value;
    *(s32 *)(obj + 0xD4) = 3;
    ssl2_return_error(obj);
}
