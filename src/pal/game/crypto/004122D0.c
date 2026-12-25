/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00514750. */
#include "common.h"
#include "names/pal/game.h"

extern s32 bigint_mul(void *, void *, void *);
extern s32 bigint_sub_signed(void *, void *, s32 *, void *);
extern s32 func_0040EB70(void *, void *, void *);
extern s32 bigint_copy(void *, void *);

s32 func_004122D0__pal(void *arg0, void *arg1, void *arg2, s32 *arg3, s32 *arg4, void *arg5, void *arg6) {
    s32 old;
    s32 ret;
    s32 m;

    old = *arg3;
    *arg3 = *arg4;
    do {
        ret = bigint_mul(arg2, arg6, arg1);
        if (ret != 0) {
            break;
        }
        if (*arg4 != old) {
            ret = func_0040EB70(arg5, arg1, arg0);
            if (ret != 0) {
                break;
            }
            *arg4 = -*arg4;
        } else {
            if (bigint_sub_signed(arg5, arg1, &m, arg0) != ret) {
                break;
            }
            *arg4 = *arg4 * m;
        }
        ret = bigint_copy(arg6, arg5);
        if (ret == 0) {
            ret = bigint_copy(arg0, arg6);
        }
    } while (0);
    return ret;
}
