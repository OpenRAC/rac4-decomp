/* cflags: @divpad -mvu0-use-vf0-vf6 */
/* PAL near miss. BYTES 45/1428 (15 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_0051A100 nonmatching/pal/shared/func_L01_0051A100.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0xC0 - 0x20];
    vu0_q mtx[3];
} Moby;

typedef struct {
    f32 f[8];
} Rows;

extern const Rows D_L01_003B37C0;
extern s32 D_0021DE40;
extern s32 D_0021DE98;

extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern vu0_q func_00475FC0(vu0_q, vu0_q, f32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* The quadword of two halves. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* A random place on the line of one of the 32 nozzles: even ones on the left, odd ones on the right. */
static __inline__ vu0_q nozzle_place(const Rows *rows, s32 i, const f32 *side, f32 near, f32 far) {
    f32 x = *side, row;

    if (!(i & 1)) {
        x = -*side;
    }
    row = rows->f[i / 4];
    return func_00475FC0(join(vu0_xy_mixed(x, row), vu0_z_float_q(near)), join(vu0_xy_mixed(0.0f, row), vu0_z_float_q(far)), func_00472EB8(0.0f, 1.0f));
}

/* The same for one side per frame: eight rows, the side changes from frame to frame. */
static __inline__ vu0_q nozzle_place_by_frame(const Rows *rows, s32 i, const f32 *side, f32 near, f32 far) {
    f32 x = *side, row;

    if (!(D_0021DE40 & 1)) {
        x = -*side;
    }
    row = rows->f[i];
    return func_00475FC0(join(vu0_xy_mixed(x, row), vu0_z_float_q(near)), join(vu0_xy_mixed(0.0f, row), vu0_z_float_q(far)), func_00472EB8(0.0f, 1.0f));
}

/* A point moved up or down by chance. */
static __inline__ vu0_q shaken(vu0_q v) {
    f32 y = func_00472EB8(-0.4f, 0.4f);

    return vu0_add_xyz(v, join(vu0_xy_mixed(0, y), vu0_z_const(0)));
}

/* Sets a vector whose parts are given as the bits of floats. */
static __inline__ void set_bits(vu0_q *v, s32 x, s32 y, s32 z) {
    *v = join(vu0_xy_const(x, y), vu0_z_const(z));
}

/* From the space of a ship to the world. */
static __inline__ void to_world(vu0_q *v, const Moby *moby) {
    *v = vu0_turn(*v, moby->mtx);
    *v = vu0_add_xyz(*v, moby->pos);
}

/* Starts the sparks behind the nozzles of a ship and under it; fewer and larger ones unless there is one player. */
void func_L01_0051A100(Moby *moby) {
    f32 side = 2.9f, near = -5.63f, far = -6.76f;
    Rows rows = D_L01_003B37C0;
    s32 count, step;
    s32 i, j;

    if (D_0021DE98 == 1 || D_0021DE98 == 0x15) {
        count = 32;
        step = 1;
    } else {
        count = 8;
        step = 10;
    }
    for (i = 0; i < count; i++) {
        vu0_q speed, at;

        if (step == 1) {
            at = shaken(nozzle_place(&rows, i, &side, near, far));
        } else {
            at = shaken(nozzle_place_by_frame(&rows, i, &side, near, far));
        }
        set_bits(&speed, 0, 0, 0xBDF5C290);
        at = vu0_turn(at, moby->mtx);
        at = vu0_add_xyz(at, moby->pos);
        if (step == 1) {
            func_L00_0061AB40(&at, &speed, func_00472E70(10, 25), 0x804080FF, 0x23, 0x40, 0, 147000.0f, 10500.0f, 0.0f, 0xE);
        } else {
            func_L00_0061AB40(&at, &speed, func_00472E70(10, 15), 0x804080FF, 0x23, 0x80, 0x30, 357000.0f, 210000.0f, 0.0f, 0xE);
        }
    }
    for (j = 0; j < 25 / step; j++) {
        vu0_q at, speed;
        f32 x, y, z;

        at = !(j & 1) ? join(vu0_xy_const(0x3FC00000, 0xC1BA6666), vu0_z_const(0x3F000000)) : join(vu0_xy_const(0xBFC00000, 0xC1BA6666), vu0_z_const(0x3F000000));
        x = func_00472EB8(-1.4f, 1.4f);
        y = func_00472EB8(-1.4f, 1.4f);
        z = func_00472EB8(-1.8f, 1.8f);
        at = vu0_add_xyz(at, vu0_join(vu0_xy_floats(x, y), vu0_z_float_q(z)));
        to_world(&at, moby);
        set_bits(&speed, 0, 0xBDF5C290, 0);
        speed = vu0_turn(speed, moby->mtx);
        if (step == 1) {
            func_L00_0061AB40(&at, &speed, func_00472E70(15, 40), 0x804080FF, 0x23, 0x40, 0, 147000.0f, 10500.0f, 0.0f, 0xE);
        } else {
            func_L00_0061AB40(&at, &speed, func_00472E70(10, 20), 0x804080FF, 0x23, 0x80, 0x30, 357000.0f, 210000.0f, 0.0f, 0xE);
        }
    }
}
