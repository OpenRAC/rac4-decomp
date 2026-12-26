#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_memset(void *, s32, s32);

/* Clears the 0x10-byte options of a disconnect request; returns 0x17 without a pointer. */
s32 dme_default_disconnect_options(void *arg0) {
    s32 var_v0;

    var_v0 = 0x17;
    if (arg0 != NULL) {
        libc_memset(arg0, 0, 0x10);
        var_v0 = 0;
    }
    return var_v0;
}
