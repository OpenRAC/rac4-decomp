/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004D0DA8. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct { s32 w[2]; } S8;

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
} S;

extern S8 D_L00_004B0BA8[];
extern s32 D_L00_004A8258[];
extern s32 D_L00_00530BA0[];
extern s32 func_L00_005331D0(s32 *);
extern s32 crypto_obj_apply_getter(s32, void *, s32);
extern s32 func_003FD478__pal(s32 *);
extern s32 func_003FD588__pal(s32, void *, S *);
extern s32 func_L00_00532880(s32, s32, void *, s32);
extern void func_003FF788__pal(s32 *);

u8 *func_L00_00559B50(u8 *arg0, u8 *arg1);

s32 func_L00_0055A090(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 *arg4, void *arg5, s32 *arg6) {
    S8 key = D_L00_004B0BA8[0];
    S info;
    s32 h = 0;
    s32 ctx = 0;
    s32 ret;

    while ((ret = func_L00_005331D0(&h)) == 0 && (ret = crypto_obj_apply_getter(h, arg5, arg0)) == 0
           && (ret = func_003FD478__pal(&ctx)) == 0) {
        info.a = arg2;
        info.b = 0;
        info.c = arg3;
        info.d = (s32)arg4;
        info.e = (s32)func_L00_00559B50((u8 *)D_L00_004A8258, (u8 *)&key);
        info.f = 0;
        ret = func_003FD588__pal(ctx, D_L00_00530BA0, &info);
        if (ret == 0) {
            ret = func_L00_00532880(ctx, h, arg1, 0);
        }
        break;
    }
    func_003FF788__pal(&h);
    *arg6 = ctx;
    return ret;
}
