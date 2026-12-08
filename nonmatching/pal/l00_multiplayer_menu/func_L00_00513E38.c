/* cflags: @ee296 @eeas -O2 -G0 */
/* Not matched: PAL SCES_532.85.
 * BYTES 21/1496 (15 words differ).
 * Register choice only: the first byte-copy loop (retail a2/a3/t0, here a3/t0/a2) and the fn720
 * pointer (retail $v0, here $v1). Needs Sony's ee-as for @eeas (docs/build/toolchain.md);
 * without it check_func reports COMPILE failed.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00513E38 nonmatching/pal/l00_multiplayer_menu/func_L00_00513E38.c --diff
 */
#include "common.h"
#include "pal/l00_random.h"

typedef struct {
    u8 pad0[0x1069C];
    u8 *buf69C;
    s32 len6A0;
    u8 *buf6A4;
    s32 len6A8;
    u8 *buf6AC;
    s32 len6B0;
    u8 pad6B4[0x6D0 - 0x6B4];
    s32 sema6D0;
    u8 pad6D4[0x70C - 0x6D4];
    s32 f70C;
    u8 pad710[0x714 - 0x710];
    s32 (*fn714)(void);
    s32 (*fn718)(u8 *, s32, s32);
    u8 pad71C[0x720 - 0x71C];
    void (*fn720)(void);
} Ctx;

extern Ctx D_004885B0;
extern s32 func_L00_00513A70(s32, s32, s32);
extern s32 func_L00_00511E40(void);
extern s32 func_00126BC0(s32);
extern s32 func_00126BF0(s32);

static inline void fill_random_bytes(u8 *p, s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        p[i] = random_byte();
    }
}

static inline void fill_random_ubytes(u8 *p, u32 n) {
    u32 i;

    for (i = 0; i <= n - 1; i++) {
        p[i] = random_byte();
    }
}

s32 func_L00_00513E38(s32 arg0, s32 arg1, s32 arg2) {
    u8 *dst;
    u8 *src;
    s32 i;
    s32 r;

    r = func_L00_00513A70(arg0, arg1, arg2);
    if (r < 0) {
        return r;
    }
    if (func_L00_00511E40() > 0) {
        return -0x259;
    }

    func_00126BC0(D_004885B0.sema6D0);
    r = D_004885B0.fn714();
    func_00126BF0(D_004885B0.sema6D0);
    if (r < 0) {
        goto fail;
    }

    dst = D_004885B0.buf6AC;
    src = D_004885B0.buf69C;
    for (i = 0; i < D_004885B0.len6A0; i++) {
        dst[i] = src[i];
    }
    D_004885B0.len6B0 = D_004885B0.len6A0;
    dst = D_004885B0.buf6AC + D_004885B0.len6B0;
    src = D_004885B0.buf6A4;
    for (i = 0; i < D_004885B0.len6A8; i++) {
        dst[i] = src[i];
    }
    D_004885B0.len6B0 += D_004885B0.len6A8;

    fill_random_bytes(D_004885B0.buf69C, 0x400);
    fill_random_ubytes(D_004885B0.buf6A4, 0x8033);

    func_00126BC0(D_004885B0.sema6D0);
    r = D_004885B0.fn718(D_004885B0.buf6AC, D_004885B0.len6B0, D_004885B0.f70C);
    func_00126BF0(D_004885B0.sema6D0);
    if (r < 0) {
        goto fail;
    }
    if (r != D_004885B0.len6B0) {
        r = -0x6B;
        goto fail;
    }
    fill_random_ubytes(D_004885B0.buf6AC, 0x8433);
    return r;

fail:
    fill_random_bytes(D_004885B0.buf69C, 0x400);
    fill_random_ubytes(D_004885B0.buf6A4, 0x8033);
    fill_random_ubytes(D_004885B0.buf6AC, 0x8433);
    func_00126BC0(D_004885B0.sema6D0);
    D_004885B0.fn720();
    func_00126BF0(D_004885B0.sema6D0);
    return r;
}
