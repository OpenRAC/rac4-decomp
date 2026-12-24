/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q basis[3];
    vu0_q position;
    vu0_q pad40[4];
} Cuboid;

typedef struct {
    s32 from;
    s32 to;
    u8 pad8[4];
    f32 bottom;
    f32 top;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern Cuboid *D_00222DA0;
extern s32 D_0021DDB8;
extern s32 D_00222B10;
extern s32 D_00222B28;

extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_L01_00555028(void *, const vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32);

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* v scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

/* A vector made half a unit longer. */
static __inline__ vu0_q longer(vu0_q v) {
    return resized(v, length_of(v) + 0.5f);
}

/* The same as resized, with the squared length stored before the root is started. */
static __inline__ vu0_q resized_side(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_open_in(v, length, saved);
}

/* A side vector made half a unit longer. */
static __inline__ vu0_q longer_side(vu0_q v) {
    return resized_side(v, length_of(v) + 0.5f);
}

/* Draws an energy wall between two cuboids: two bands with the same place, the second one wider, their pictures moving with the
 * frame counter. */
void func_L01_004E6080(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q from, way;
    f32 length;

    if (vars->from == -1 || vars->to == -1) {
        return;
    }
    from = D_00222DA0[vars->from].position;
    way = vu0_sub_xyz(D_00222DA0[vars->to].position, from);
    length = length_of(way);
    {
        vu0_q rows[4];
        vu0_q side;
        f32 low, start;

        func_0044D538(&D_00222B10, 28);
        func_0044D2B8(&D_00222B10, 1, 1, 1);
        rows[0] = way;
        side = vu0_join(vu0_pair_const_q(0, 0), vu0_pair_mixed(vars->top - vars->bottom, 1.0f));
        rows[2] = side;
        side = vu0_cross_xyz(way, side, way);
        rows[1] = resized(side, length);
        rows[3] = vu0_set_z(from, vu0_load_x(vars->bottom));
        low = (D_0021DDB8 % 120) / 120.0f;
        func_L01_00555028(&D_00222B28, rows, 0xFF004050, 0xFF004050, 16, 0, 1, low, 0.0f, 1.0f);
        func_0044D538(&D_00222B10, 11);
        func_0044D2B8(&D_00222B10, 1, 1, 1);
        rows[0] = longer(rows[0]);
        rows[1] = longer_side(rows[1]);
        start = (D_0021DDB8 % 120) / 120.0f;
        low = (D_0021DDB8 % 50) / 50.0f;
        func_L01_00555028(&D_00222B28, rows, 0xB0103060, 0xB0103060, 16, 0, 1, low, start, 1.0f);
    }
}
