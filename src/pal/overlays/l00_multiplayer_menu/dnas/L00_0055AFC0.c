/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004D1D28. */
#include "common.h"
#include "names/pal/levels.h"

extern s32 func_L00_0055AC70(s32, s32, s32, s32);
extern s32 func_L00_0055A860__pal(s32, s32, s32 *);

s32 func_L00_0055AFC0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4)
{
    s32 t;

    if (func_L00_0055A860__pal(a1, a3, &t) != 0 || func_L00_0055AC70(t, a0, a2, a4) != 0) {
        return -1;
    }
    return dnas_finish_decrypt_mp(t) ? -1 : 0;
}
