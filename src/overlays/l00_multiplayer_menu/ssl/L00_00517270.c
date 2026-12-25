/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

extern u8 *func_L00_0052D718(s32);

/* Copies the certificate's validity start into out as a borrowed value (type, length and data).
   Returns 1 if available. */
s32 func_L00_00517270(s32 cert, u8 *out) {
    s32 ret = 0;
    u8 *time = func_L00_0052D718(cert);
    if (time != NULL && out != NULL) {
        ret = 1;
        *(u64 *)(out + 8) = *(u32 *)time;
        *(s32 *)(out + 0x10) = *(s32 *)(time + 8);
        *(s32 *)out = *(s32 *)(time + 4);
    }
    return ret;
}
