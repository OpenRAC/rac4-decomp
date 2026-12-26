/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 libc_fclose(u8 *arg0);

// Release the buffer at +0x20 if active, clear the active flag; 1 if +0x10 set.
s32 file_free(s32 *arg0) {
    if (arg0 == 0) {
        return 0;
    }
    if (arg0[4] == 0) {
        return 1;
    }
    if (arg0[3] != 0 && arg0[8] != 0) {
        libc_fclose((u8 *)arg0[8]);
        arg0[8] = 0;
    }
    arg0[3] = 0;
    return 1;
}
