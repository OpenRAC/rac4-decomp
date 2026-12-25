/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

extern s32 i2d_X509_NAME(u8 *, s32);

/* Re-encodes an X.509 name and points out at its bytes with tag 0x2D. Returns 1 if available. */
s32 ssl_get_encoded_name(u8 *name, u8 *out) {
    s32 ret = 0;

    if (i2d_X509_NAME(name, 0) > 0) {
        if (out != 0) {
            if (*(u8 **)(name + 0xC) != 0) {
                *(s64 *)(out + 8) = *(s32 *)*(u8 **)(name + 0xC);
                ret = 1;
                *(s32 *)(out + 0x10) = *(s32 *)(*(u8 **)(name + 0xC) + 4);
                *(s32 *)out = 0x2D;
            }
        }
    }
    return ret;
}
