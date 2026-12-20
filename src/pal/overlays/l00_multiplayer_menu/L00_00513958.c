/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004D7658. */
#include "common.h"

extern u8 D_L00_004889E4[];
extern s32 func_L00_00509938(void *, void *, void *, void *, void *);

s32 func_L00_00513958(void *a0)
{
    u8 *b = D_L00_004889E4;
    s32 r = func_L00_00509938(b, b + 0x10000, b + 0x10130, a0, b + 0x10100);

    if (r >= 0) {
        r = 0x90;
    }
    return r;
}
