/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00511DB0. */
#include "common.h"

typedef struct { s32 cap; s32 n; long *d; } S_00510EF0;
extern s32 func_00413B10__pal(void *);
extern s32 func_00410AF8(void *, void *, void *, void *);
extern s32 func_00410CF8__pal(void *, void *, void *, void *, void *);
extern s32 func_00410998__pal(void *, void *, void *, void *);
typedef struct { s32 cap; s32 n; long *d; } S_00511DB0;
extern s32 func_0040EA70(S_00510EF0 *, S_00510EF0 *);

s32 func_0040F930__pal(void *arg0, s32 count, s32 *tbl, s32 n, void *arg4, void *tmp, void *arg6, void *out, void *arg8) {
    S_00511DB0 *buf = arg0;
    s32 ret;
    s32 i;
    s32 a;
    s32 b;
    s32 flag;

    do {
        ret = func_00413B10__pal(arg8);
        if (ret != 0) break;
        ret = func_0040EA70((S_00510EF0 *)buf, tmp);
        if (ret != 0) break;
        a = tbl[0];
        b = tbl[1];
        flag = 0;
        for (i = 2;;) {
            ret = func_00413B10__pal(arg8);
            if (ret != 0) goto out;
            if (flag == 1) {
                ret = func_00410AF8(out, arg6, arg4, tmp);
                if (ret != 0) goto out;
                a--;
                flag = 0;
            }
            while (a > 0) {
                ret = func_00410AF8(tmp, arg6, arg4, out);
                if (ret != 0) break;
                a--;
                flag = 1;
                if (a <= 0) break;
                ret = func_00410AF8(out, arg6, arg4, tmp);
                if (ret != 0) break;
                a--;
                flag = 0;
            }
            if (ret != 0) goto out;
            if (b != 0) {
                b = (b - 1) >> 1;
                if (flag == 0) {
                    ret = func_00410CF8__pal(&buf[b], tmp, arg6, arg4, out);
                    if (ret != 0) goto out;
                    flag = 1;
                } else {
                    ret = func_00410CF8__pal(&buf[b], out, arg6, arg4, tmp);
                    if (ret != 0) goto out;
                    flag = 0;
                }
            }
            if (i >= n) break;
            a = tbl[i];
            b = tbl[i + 1];
            i += 2;
            if (a == 0) break;
        }
        if (ret != 0) break;
        if (flag == 0) {
            ret = func_00410998__pal(tmp, arg6, arg4, out);
        } else {
            ret = func_00410998__pal(out, arg6, arg4, tmp);
            if (ret != 0) break;
            ret = func_0040EA70(tmp, out);
        }
    } while (0);
out:
    return ret;
}
