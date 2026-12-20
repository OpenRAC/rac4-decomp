/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004FE328 (src/levels/39_multiplayer_menu/L39_004FE1C8.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

extern s32 D_004A3054 __attribute__((section(".data")));

typedef struct S_004FE328 {
    s32 f0;
    s32 f4;
    s32 (*f8)(struct S_004FE328 *);
} S_004FE328;

typedef struct E_004FE328 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} E_004FE328;
extern E_004FE328 func_00476F88[];

s32 func_L00_0053A138(s32 a0, s32 lo, s32 hi, s32 flags) {
    S_004FE328 *(*getobj)(void) = (S_004FE328 *(*)(void))a0;
    S_004FE328 *o;
    s32 r;
    s32 i;
    s32 j = -1;
    s32 f;
    s32 u;

    o = getobj();
    r = o->f8(o);
    if (r != 0) {
        return r;
    }
    if (!(flags & 2)) {
        if (lo != -1) {
            lo = lo * 64 - 63;
        }
        if (hi != -1) {
            hi = hi * 64;
        }
    }
    if (lo == -1 || hi == -1) {
        if (lo == -1) {
            if (o->f0 != 0) {
                lo = (o->f0 - 1) * 64 + 1;
            } else {
                lo = 0;
            }
        }
        if (hi == -1) {
            if (o->f0 != 0) {
                hi = o->f0 * 64;
            } else {
                hi = 0x7FFFFFFF;
            }
        }
    }
    flags |= 2;
    f = flags & 1;
    j = -1;
    for (i = 0; i < D_004A3054; i++) {
        u = func_00476F88[i].fC & 1;
        if (!u && j == -1) {
            j = i;
        }
        if ((f && u) == f) {
            if (!(func_00476F88[i].f4 < lo)) {
                break;
            }
        }
    }
    if (i == D_004A3054) {
        if (f) {
            i = (j != -1) ? j : 0;
        }
        return func_L00_0053A060(a0, lo, hi, flags, i);
    }
    r = func_L00_0053A060(a0, lo, hi, flags, i);
    if (r != 0) {
        return r;
    }
    i++;
    j++;
    if (i == D_004A3054) {
        return 0;
    }
    if (f) {
        while ((u = func_00476F88[i].fC & 1) == f) {
            if (hi < func_00476F88[i].f8) {
                if (!(hi < func_00476F88[i].f4)) {
                    func_00476F88[i].f4 = hi + 1;
                    break;
                }
            } else {
                func_L00_00539FD8(i);
                j--;
            }
            if (!(i < j)) {
                break;
            }
        }
    } else {
        for (;;) {
            if (!(hi < func_00476F88[i].f8)) {
                func_L00_00539FD8(i);
                if (!(i < D_004A3054)) {
                    goto done;
                }
                continue;
            }
            if (!(hi < func_00476F88[i].f4)) {
                func_00476F88[i].f4 = hi + 1;
            }
            break;
        }
    }
done:
    return 0;
}
