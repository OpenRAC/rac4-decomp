/* cflags: -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp L39_004D4700.c. */
#include "common.h"
#include "names/pal/levels.h"

extern s32 D_00498CA4;

s32 dnas_login_cancel_requested(void)
{
    return D_00498CA4 > 0;
}
