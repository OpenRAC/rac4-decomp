/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_printf(s32);
extern s32 str_eff_dis[];
extern s32 str_does_not_expire[];

// Calls a helper on the first global, and on the second when the argument is set; returns 0.
s32 voice_check_license_expiry(s32 arg0) {
    s32 pad[4];
    libc_printf((s32)str_eff_dis);
    if (arg0 != 0) {
        libc_printf((s32)str_does_not_expire);
    }
    return 0;
}
