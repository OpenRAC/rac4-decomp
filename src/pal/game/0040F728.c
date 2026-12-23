/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00511BA8. */
#include "common.h"

typedef struct { s32 cap; s32 n; long *d; } S;
extern void func_00410468(s32 *);
extern void func_00410478(void *);
extern void *func_004033B0(s32);
extern void func_00403440(void *);
extern s32 func_00410830__pal(void *, void *, void *);
extern s32 func_00410AF8(void *, void *, void *, void *);
extern s32 func_00413B10__pal(void *);
extern s32 func_00410CF8__pal(void *, void *, void *, void *, void *);
extern s32 func_0040F930__pal(void *, s32, s32 *, s32, void *, void *, void *, void *, void *);

s32 func_0040F728__pal(void *arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5, void *arg6, void *arg7, void *arg8) {
    S tmp;
    S *buf;
    s32 count;
    s32 ret;
    s32 i;

    func_00410468((s32 *) &tmp);
    do {
        count = 1 << (arg3 - 1);
        buf = func_004033B0(count * sizeof(S));
        if (buf == 0) {
            count = 0;
            ret = 0x100;
            break;
        }
        for (i = 0; i < count; i++) {
            func_00410468((s32 *) &buf[i]);
        }
        ret = func_00410830__pal(arg0, arg5, buf);
        if (ret != 0) break;
        if (arg4 != 1) {
            ret = func_00410AF8(buf, arg5, arg6, &tmp);
            if (ret != 0) break;
            ret = func_00413B10__pal(arg8);
            if (ret != 0) break;
            for (i = 1; i < count && 2 * i + 1 <= arg4; i++) {
                ret = func_00410CF8__pal(&buf[i - 1], &tmp, arg5, arg6, &buf[i]);
                if (ret != 0) break;
            }
            if (ret != 0) break;
        }
        ret = func_0040F930__pal(buf, count, arg1, arg2, arg6, &tmp, arg5, arg7, arg8);
    } while (0);
    if (buf != 0) {
        for (i = 0; i < count; i++) {
            func_00410478(&buf[i]);
        }
        func_00403440(buf);
    }
    func_00410478(&tmp);
    return ret;
}
