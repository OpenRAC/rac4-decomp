/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00511BA8. */
#include "common.h"
#include "names/pal/game.h"

typedef struct { s32 cap; s32 n; long *d; } BigNumber;
extern void bigint_init(s32 *);
extern void bigint_free(void *);
extern void *lib_malloc(s32);
extern void lib_free(void *);
extern s32 bigint_to_montgomery(void *, void *, void *);
extern s32 montgomery_square(void *, void *, void *, void *);
extern s32 cancel_check(void *);
extern s32 montgomery_multiply(void *, void *, void *, void *, void *);
extern s32 bigint_mod_exp_loop(void *, s32, s32 *, s32, void *, void *, void *, void *, void *);

s32 bigint_mod_exp_table_run(void *arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5, void *arg6, void *arg7, void *arg8) {
    BigNumber tmp;
    BigNumber *buf;
    s32 count;
    s32 ret;
    s32 i;

    bigint_init((s32 *) &tmp);
    do {
        count = 1 << (arg3 - 1);
        buf = lib_malloc(count * sizeof(BigNumber));
        if (buf == 0) {
            count = 0;
            ret = 0x100;
            break;
        }
        for (i = 0; i < count; i++) {
            bigint_init((s32 *) &buf[i]);
        }
        ret = bigint_to_montgomery(arg0, arg5, buf);
        if (ret != 0) break;
        if (arg4 != 1) {
            ret = montgomery_square(buf, arg5, arg6, &tmp);
            if (ret != 0) break;
            ret = cancel_check(arg8);
            if (ret != 0) break;
            for (i = 1; i < count && 2 * i + 1 <= arg4; i++) {
                ret = montgomery_multiply(&buf[i - 1], &tmp, arg5, arg6, &buf[i]);
                if (ret != 0) break;
            }
            if (ret != 0) break;
        }
        ret = bigint_mod_exp_loop(buf, count, arg1, arg2, arg6, &tmp, arg5, arg7, arg8);
    } while (0);
    if (buf != 0) {
        for (i = 0; i < count; i++) {
            bigint_free(&buf[i]);
        }
        lib_free(buf);
    }
    bigint_free(&tmp);
    return ret;
}
