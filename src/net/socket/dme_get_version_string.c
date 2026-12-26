#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_sprintf(s32 a0, void *a1, s32 a2, s32 a3, s32 a4);
extern char dme_library_version_format[];

/* Returns 0x17 for a null handle, otherwise reports the event through `libc_sprintf` and returns 0. */
u64 dme_get_version_string(s32 arg0) {
    u64 var_v0;

    var_v0 = 0x17;
    if (arg0 != 0) {
        libc_sprintf(arg0, dme_library_version_format, 2, 0xA, 0x68);
        var_v0 = 0;
    }
    return var_v0;
}
