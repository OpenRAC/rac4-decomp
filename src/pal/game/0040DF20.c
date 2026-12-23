/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_005103A0. */
#include "common.h"

typedef struct { s32 f0; s32 f4; s32 f8; } Frame;

typedef struct {
    s32 f0;
    u32 depth;
    s32 f8;
    Frame **frames;
    s32 f10;
    s32 f14;
    s32 f18;
} Ctx;

typedef struct Item {
    u32 flags;
    s32 f4;
    s32 (*cb)(Ctx *, s32, s32, void *);
    s32 tag;
    s32 f10;
} Item;

extern u8 D_003CD3E0[];

s32 func_0040DF20__pal(Ctx *ctx, Item *item, void **args, s32 *out) {
    extern s32 func_0040E5F8(Ctx *, s32, Item *);
    extern s32 func_0040A810__pal(Ctx *, s32, s32, void *, s32);
    extern void func_0040A9D0(u32 *, Item *);
    extern s32 func_0040B130__pal(s32, Item *, s32, s32, s32 *);
    extern void func_0040B300__pal(s32 *);
    extern s32 func_0040E6D8(Ctx *);
    extern s32 func_0040E728__pal(Ctx *);
    s32 st;
    u32 skip;
    u32 depth;
    s32 count;
    s32 rc;
    u32 flags;
    s32 num;
    s32 type;
    s32 i;
    u32 d;
    s32 *v;

    *out = 0;
    count = -1;
    depth = ctx->depth;
    st = 0;
    do {
        flags = item->flags & ~0x200;
        if (item->cb != 0) {
            num = item->flags & 0x1FF;
            rc = item->cb(ctx, num, 0, args[item->tag]);
            if (rc != 0) {
                st = ctx->f18;
                func_0040B300__pal(&st);
                return func_0040B130__pal(rc, item, st, -1, out);
            }
            if (depth < ctx->depth) {
                if (ctx->frames[ctx->depth - 1]->f8 != 0x103) {
                    goto done;
                }
                ctx->depth--;
                rc = func_0040E5F8(ctx, num, item);
                if (rc != 0) {
                    return func_0040B130__pal(rc, item, st, -1, out);
                }
                rc = func_0040A810__pal(ctx, 0x103, 0, 0, 0);
                if (rc != 0) {
                    return func_0040B130__pal(rc, item, st, -1, out);
                }
                break;
            }
        } else {
            v = args[item->tag];
            if (v != 0) {
                rc = func_0040A810__pal(ctx, 0x100, 0, (void *)v[0], v[1]);
                if (rc != 0) {
                    return func_0040B130__pal(rc, item, st, -1, out);
                }
                break;
            }
        }
        if (!(flags & 0x20)) {
            if (item->flags & 0x200) {
                return 0;
            }
            return func_0040B130__pal(0x809, item, st, -1, out);
        }
        if ((flags & 0xC0) && !(flags & 0x1000)) {
            rc = func_0040E5F8(ctx, flags & 0x1FF, item);
            if (rc != 0) {
                return func_0040B130__pal(rc, item, st, -1, out);
            }
            rc = func_0040DF20__pal(ctx, item + 1, args, &st);
            if (rc != 0) {
                return func_0040B130__pal(rc, item, st, -1, out);
            }
            rc = func_0040A810__pal(ctx, 0x103, 0, 0, 0);
            if (rc != 0) {
                return func_0040B130__pal(rc, item, st, -1, out);
            }
            break;
        }
        if (item[1].flags == 0x103) {
            if (item->flags & 0x200) {
                return 0;
            }
            return func_0040B130__pal(0x809, item, st, -1, out);
        }
        if (flags & 0x400) {
            if (item->cb == 0) {
                return func_0040B130__pal(0x804, item, st, -1, out);
            }
            type = flags & 0x1FF;
            rc = func_0040E5F8(ctx, type, item);
            if (rc != 0) {
                return func_0040B130__pal(rc, item, st, -1, out);
            }
            do {
                rc = func_0040DF20__pal(ctx, item + 1, args, &st);
                count++;
                if (rc != 0) {
                    return func_0040B130__pal(rc, item, st, count, out);
                }
                d = ctx->depth;
                rc = item->cb(ctx, type, 0, args[item->tag]);
                if (rc != 0) {
                    st = ctx->f18;
                    func_0040B300__pal(&st);
                    return func_0040B130__pal(rc, item, st, count, out);
                }
            } while (!(d < ctx->depth) || ctx->frames[ctx->depth - 1]->f8 != 0x103);
            ctx->frames[ctx->depth - 1]->f0 = (flags == 0x431 || (flags & 0x3020) == 0x3020) ? (s32)(D_003CD3E0 + 1) : 0;
            break;
        }
        if (flags - 0x30 < 2 || (flags & 0x1000)) {
            rc = func_0040E5F8(ctx, flags & 0x1FF, item);
            if (rc != 0) {
                return func_0040B130__pal(rc, item, st, -1, out);
            }
            for (i = 1; item[i].flags != 0x103; i += skip) {
                rc = func_0040DF20__pal(ctx, &item[i], args, &st);
                if (rc != 0) {
                    return func_0040B130__pal(rc, item, st, -1, out);
                }
                func_0040A9D0(&skip, &item[i]);
            }
            rc = func_0040A810__pal(ctx, 0x103, 0, (flags == 0x31 || (flags & 0x3020) == 0x3020) ? D_003CD3E0 + 1 : 0, 0);
            if (rc != 0) {
                return func_0040B130__pal(rc, item, st, -1, out);
            }
            break;
        }
    } while (0);
done:
    if (depth == 0) {
        if (ctx->depth != 0 && ctx->frames[ctx->depth - 1]->f8 == 0x103) {
            rc = func_0040E6D8(ctx);
            if (rc != 0) {
                return func_0040B130__pal(rc, item, st, -1, out);
            }
        }
        rc = func_0040E728__pal(ctx);
        if (rc != 0) {
            return func_0040B130__pal(rc, item, st, -1, out);
        }
    }
    return 0;
}
