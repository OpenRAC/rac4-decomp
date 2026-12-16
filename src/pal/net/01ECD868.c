/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char _p0[0x28];
    s32 f28;
    s32 f2C;
} Entry30;

typedef struct {
    char _p0[0xF8];
    u32 fF8;
    u32 fFC;
    u32 f100;
    u32 f104;
    u32 f108;
    char _p10C[0x158 - 0x10C];
    s32 f158;
    s32 f15C;
    s32 f160;
    s32 f164;
    s32 f168;
    Entry30 *f16C;
    s32 f170;
    s32 f174;
    s32 f178;
    s32 f17C;
} Ctx;

extern Ctx *D_00167F38;
extern s32 func_01EA9550(s32 *arg0, s64 arg1);
extern s32 func_01EA42D8(s32);

/* Allocates every buffer of the session context; returns the first nonzero status, else 0. */
s32 func_01ECD868__pal(void) {
    u32 i;

    if (D_00167F38->fF8 != 0 && D_00167F38->fFC != 0) {
        s32 r = func_01EA42D8(func_01EA9550(&D_00167F38->f158, D_00167F38->fF8 * 4));
        if (r != 0) {
            return r;
        }
        r = func_01EA42D8(func_01EA9550(&D_00167F38->f15C, D_00167F38->fF8 * 4));
        if (r != 0) {
            return r;
        }
        r = func_01EA42D8(func_01EA9550(&D_00167F38->f160, D_00167F38->fF8 * 4));
        if (r != 0) {
            return r;
        }
        r = func_01EA42D8(func_01EA9550(&D_00167F38->f168, D_00167F38->fF8 * D_00167F38->fFC * 32));
        if (r != 0) {
            return r;
        }
        r = func_01EA42D8(func_01EA9550((s32 *)&D_00167F38->f16C, D_00167F38->fF8 * 48));
        if (r != 0) {
            return r;
        }
        for (i = 0; i < D_00167F38->fF8; i++) {
            r = func_01EA42D8(func_01EA9550(&D_00167F38->f16C[i].f28, D_00167F38->fFC * 4));
            if (r != 0) {
                return r;
            }
            r = func_01EA42D8(func_01EA9550(&D_00167F38->f16C[i].f2C, D_00167F38->fFC * 4));
            if (r != 0) {
                return r;
            }
        }
    }
    if (D_00167F38->f100 != 0) {
        s32 r = func_01EA42D8(func_01EA9550(&D_00167F38->f17C, D_00167F38->f100 * 4));
        if (r != 0) {
            return r;
        }
    }
    if (D_00167F38->f104 != 0) {
        s32 r = func_01EA42D8(func_01EA9550(&D_00167F38->f164, D_00167F38->f104 * 4));
        if (r != 0) {
            return r;
        }
    }
    if (D_00167F38->f108 != 0) {
        s32 r = func_01EA42D8(func_01EA9550(&D_00167F38->f170, D_00167F38->f108 * 4));
        if (r != 0) {
            return r;
        }
        r = func_01EA42D8(func_01EA9550(&D_00167F38->f174, D_00167F38->f108 * 4));
        if (r != 0) {
            return r;
        }
        r = func_01EA42D8(func_01EA9550(&D_00167F38->f178, D_00167F38->f108 * 4));
        if (r != 0) {
            return r;
        }
    }
    return 0;
}
