/* NTSC-U: SIZE ours 660 / disc 692.
 * The handler chain and timeout updates have a shorter branch layout.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_00774710 nonmatching/l00_multiplayer_menu/func_L00_00774710.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0x20];
    void *f38;
    void *f3C;
    void *f40;
    void *f44;
    void *f48;
    void *f4C;
    void *f50;
    void *f54;
    void *f58;
    u8 pad5C[4];
    void *f60;
    u8 *f64;
    void *f68;
    u8 pad6C[0x1C];
    s32 f88;
    s32 f8C;
} Type1;

extern u8 D_172160[];
extern s32 func_0015B558(void);
extern s32 func_00161340(void);
extern s32 func_00161128(void);
extern s32 func_L00_0077C720(void *);
extern s32 func_L00_00766520(void *);
extern s32 func_L00_00769628(void *);
extern s32 func_L00_0076CC40(void *);
extern s32 func_L00_0076FD68(void *);
extern s32 func_L00_00770B08(void *);
extern s32 func_L00_00770FA0(void *);
extern s32 func_L00_00771BD8(void *);
extern s32 func_L00_007730B0(void *);
extern s32 func_L00_007758B8(void *);
extern s32 func_L00_00777A90(void *);

/* Updates timeout counters and runs the active menu handlers in order. */
s32 func_L00_00774710(Type1 *ctx)
{
    s32 ok = 1;

    if (D_172160[0x2D4] == 0) {
        return 0;
    }
    if (func_0015B558() != 0) {
        ctx->f10 = 8;
        if (ctx->f14 == 0) {
            ctx->f14 = 8;
        }
        ok = 0;
    }
    if (*(s32 *)(D_172160 + 0x2C4) != 0) {
        ++ctx->f88;
    } else {
        ctx->f88 = 0;
    }
    if (ctx->f88 >= 61) {
        ctx->f10 = 8;
        if (ctx->f14 == 0) {
            ctx->f14 = 8;
        }
        ok = 0;
    }
    if (func_00161340() != 0) {
        if (*(s32 *)(D_172160 + 0x2C0) != 0) {
            ++ctx->f8C;
        } else {
            ctx->f8C = 0;
        }
        if (ctx->f8C >= 61) {
            ctx->f10 = 8;
            if (ctx->f14 == 0) {
                ctx->f14 = 8;
            }
            ok = 0;
        }
    }
    if (ok != 0 && ctx->f64 != NULL &&
        (ctx->f64[0x11E] == 0 || ctx->f64[0x175] != 0)) {
        return ok;
    }
    if (ok != 0 && ctx->f68 != NULL) {
        ok = func_L00_0077C720(ctx->f68);
    }
    if (ok != 0 && ctx->f38 != NULL) {
        ok = func_L00_00766520(ctx->f38);
    }
    if (ok != 0 && ctx->f3C != NULL) {
        ok = func_L00_00769628(ctx->f3C);
    }
    if (ok != 0 && ctx->f40 != NULL) {
        ok = func_L00_0076CC40(ctx->f40);
    }
    if (ok != 0 && ctx->f48 != NULL && func_00161128() != -1) {
        ok = func_L00_0076FD68(ctx->f48);
    }
    if (ok != 0 && ctx->f44 != NULL) {
        ok = func_L00_00770B08(ctx->f44);
    }
    if (ok != 0 && ctx->f4C != NULL) {
        ok = func_L00_00770FA0(ctx->f4C);
    }
    if (ok != 0 && ctx->f50 != NULL) {
        ok = func_L00_00771BD8(ctx->f50);
    }
    if (ok != 0 && ctx->f54 != NULL) {
        ok = func_L00_007730B0(ctx->f54);
    }
    if (ok != 0 && ctx->f58 != NULL) {
        ok = func_L00_007758B8(ctx->f58);
    }
    if (ok != 0 && ctx->f60 != NULL) {
        ok = func_L00_00777A90(ctx->f60);
    }
    return ok;
}
