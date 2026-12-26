/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

extern s32 D_1D229C;

/* Returns whether the sound handle at D_001D229C is set (not -1). */
s32 disc_read_bank_is_done(void) {
    return D_1D229C != -1;
}
