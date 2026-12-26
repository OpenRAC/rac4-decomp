/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004D0D68. */
#include "common.h"
#include "names/pal/levels.h"

u8 *dnas_unmask_attribute_name_mp(u8 *arg0, u8 *arg1) {
    s32 i;

    for (i = 0; i < 8; i++) {
        arg1[i] ^= arg0[i];
    }
    return arg1;
}
