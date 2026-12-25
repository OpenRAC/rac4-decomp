/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* Reads a line from a BIO through its gets method, calling the BIO callback before (5) and after
   (0x85). Returns the byte count, or -2 when the BIO cannot. */
s64 BIO_gets(u8 *bio, s32 buffer, s32 size) {
    u8 *method;
    void *callback;
    s64 result;

    if (bio == NULL || *(u8 **)bio == NULL || *(void **)(*(u8 **)bio + 0x14) == NULL) {
        ERR_put_error(0x20, 0x66, 0x6F, 0, 0);
        return -2;
    }
    callback = *(void **)(bio + 0x4);
    if (callback != NULL) {
        result = (s32)((s64 (*)(u8 *, s32, s32, s32, s32, s32))callback)(bio, 5, buffer, size, 0, 1);
        if (result <= 0) {
            return result;
        }
    }
    if (*(s32 *)(bio + 0xC) == 0) {
        ERR_put_error(0x20, 0x66, 0x6E, 0, 0);
        return -2;
    }
    method = *(u8 **)bio;
    result = ((s64 (*)(u8 *, s32, s32))*(void **)(method + 0x14))(bio, buffer, size);
    if (callback != NULL) {
        result = (s32)((s64 (*)(u8 *, s32, s32, s32, s32, s64))callback)(bio, 0x85, buffer, size, 0, result);
    }
    return result;
}
