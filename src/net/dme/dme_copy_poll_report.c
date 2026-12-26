#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_memcpy(s32, char *, s32);
extern char dme_poll_report[];

/* Returns 10 when the handle is null, otherwise clears it through `libc_memcpy` and returns 0. */
s32 dme_copy_poll_report(s32 a0) {
    s32 var_v0;

    var_v0 = 0xA;
    if (a0 != 0) {
        libc_memcpy(a0, dme_poll_report, 0x28);
        var_v0 = 0;
    }
    return var_v0;
}
