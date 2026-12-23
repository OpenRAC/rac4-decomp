/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"

extern void *func_L00_005083B8(void);

/* Return the TLS 1.0 client method for version 0x301 or null. */
void *func_L00_00508388(s32 version) {
    void *method;
    if (version == 0x301) {
        method = func_L00_005083B8();
    } else {
        method = 0;
    }
    return method;
}
