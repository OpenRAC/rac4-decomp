/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_printf(const char *fmt, ...);
extern s32 D_0016F8E0[];
extern s32 headset_sema[];
extern char D_001A3D50[];

/* Takes the pointer stored in D_0016F8E0, copies the value it points to into *arg0 and clears it. */
s32 func_001525A8(s32 *arg0) {
    if (headset_sema[0] == -1) {
        return 0x8000000A;
    }
    if (arg0 == NULL) {
        libc_printf(D_001A3D50);
        return 0x80000004;
    }
    *arg0 = *(s32 *)D_0016F8E0[0];
    *(s32 *)D_0016F8E0[0] = 0;
    return 0;
}
