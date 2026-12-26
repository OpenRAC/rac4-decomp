/* cflags: -G0 */
#include "common.h"
#include "names/levels.h"
extern s32 D_00498CA4;

/* Return whether a cancel of the DNAS login was requested. */
s32 dnas_login_cancel_requested(void) {
    return D_00498CA4 > 0;
}
