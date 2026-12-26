/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 volume_moby_interface[];

/* When arg1 is zero, write 80 and return the opaque data address. */
s32 volume_moby_get_interface(s32 arg0, s32 arg1, u32 *arg2) {
    if (arg1)
        return 0;
    *arg2 = 80;
    return (u32)volume_moby_interface;
}
