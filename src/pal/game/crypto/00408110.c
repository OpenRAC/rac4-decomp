/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct { char _p0[0xC]; s32 fC; } Obj;
typedef struct { char _p0[4]; s32 (*make_entry)(s32 *, Obj *); } Ops;
typedef struct Entry {
    s32 type;
    s32 kind;
    Ops *maker;
    s32 fC;
} Entry;
typedef struct Ctx {
    s32 f0;
    s32 type;
    s32 f8;
    s32 (*try_handler)(struct Ctx *, s32, s32, Entry *, s32, s32);
} Ctx;
typedef struct {
    s32 f0;
    s32 f4;
} Src;

extern s32 alg_fetch_or_make_entry(Obj *, s32 *, Ops *);

/* Walks a null-terminated list of handlers matching ctx->f4 and kind, returning the first final status. */
s32 func_00408110__pal(Src *src, Ctx *ctx, s32 kind, Obj *obj, s32 arg, Entry **list, s32 arg2, s32 unused)
{
    s32 key;
    s32 r;
    s32 err = 0x221;

    for (; *list != 0; list++) {
        if ((*list)->type == ctx->type && (*list)->kind == kind) {
            if ((*list)->maker != 0) {
                r = alg_fetch_or_make_entry(obj, &key, (*list)->maker);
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
            r = ctx->try_handler(ctx, key, arg, *list, src->f4, arg2);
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
