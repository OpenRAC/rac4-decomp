/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

extern s32 func_L00_004F8420(void *entry, s32 value);

/* Stores the context's verify mode and callback, and passes the callback to its certificate
   store when there is one. */
void ssl_ctx_set_verify(u8 *obj, s32 kind, s32 value) {
    void *entry = *(void **)(obj + 0x18);

    *(s32 *)(obj + 0xAC) = kind;
    *(s32 *)(obj + 0xB0) = value;
    if (entry != NULL) {
        func_L00_004F8420(entry, value);
    }
}

extern void func_L00_00502420(u8 *obj);

/* When +0xD4 is clear, record the value and tail-call the helper. */
void func_L00_00502400(u8 *obj, s32 value) {
    if (*(s32 *)(obj + 0xD4) != 0) {
        return;
    }
    *(s32 *)(obj + 0xD8) = value;
    *(s32 *)(obj + 0xD4) = 3;
    func_L00_00502420(obj);
}
