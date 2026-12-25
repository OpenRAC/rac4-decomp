/* cflags: -G0 */
#include "common.h"
extern s32 D_00498CA4;

/* Return whether a cancel of the DNAS login was requested. */
s32 func_L00_00511940(void) {
    return D_00498CA4 > 0;
}
