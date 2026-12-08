/* cflags: @ee296 -O2 -G0 */
/* Not matched: PAL SCES_532.85.
 * Exact, but only with a seven-argument signature.
 * It takes seven arguments, as the PAL code does, but src/game/004071F0.c, 00407448.c and
 * 00407478.c declare it with eight, so it stays out of src/ until those callers agree.
 * Reproduce: python3 tools/check_func.py --version pal func_00408110 nonmatching/pal/game/func_00408110.c --diff
 */
#include "common.h"

typedef struct { char _p0[0xC]; s32 fC; } Obj;
typedef struct { char _p0[4]; s32 (*f4)(s32 *, Obj *); } Ops;
typedef struct Entry {
    s32 f0;
    s32 f4;
    Ops *f8;
    s32 fC;
} Entry;
typedef struct Ctx {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 (*fC)(struct Ctx *, s32, s32, Entry *, s32, s32);
} Ctx;
typedef struct {
    s32 f0;
    s32 f4;
} Src;

extern s32 func_00408490(Obj *, s32 *, Ops *);

/* Walks a null-terminated list of handlers matching ctx->f4 and kind, returning the first final status. */
s32 func_00408110(Src *src, Ctx *ctx, s32 kind, Obj *obj, s32 arg, Entry **list, s32 arg2)
{
    s32 key;
    s32 r;
    s32 err = 0x221;

    for (; *list != 0; list++) {
        if ((*list)->f0 == ctx->f4 && (*list)->f4 == kind) {
            if ((*list)->f8 != 0) {
                r = func_00408490(obj, &key, (*list)->f8);
                if (r != 0) {
                    if (r == 0x206 || r == 0x20B || r == 0x207) {
                        return r;
                    }
                    err = r;
                    continue;
                }
            } else {
                key = 0;
            }
            r = ctx->fC(ctx, key, arg, *list, src->f4, arg2);
            if (r != 0) {
                if (r == 0x206 || r == 0x20B || r == 0x207) {
                    return r;
                }
                err = r;
            } else {
                ctx->f0 = (*list)->fC;
                return r;
            }
        }
    }
    return err;
}
