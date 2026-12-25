/* cflags: -ffast-math @divpad -G16 -mvu0-use-vf0-vf8 */
/* PAL near miss. BYTES 8/868 (2 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_004C79E8 nonmatching/pal/shared/func_L01_004C79E8.c --diff */
#include "vu0.h"

typedef struct {
    vu0_q *points;
    s32 *colors;
    f32 (*coords)[2];
} DrawContext;

typedef struct {
    u8 pad0[0xE8];
    f32 fE8;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x48];
    f32 yaw;
} Moby;

extern DrawContext D_00222C10;
extern vu0_q D_003AC880[];
extern f32 D_003AC8C0[][4][2];
extern void func_0044DBE0(void *, s32);
extern void func_0044D960(void *, s32, s32, s32);
extern void func_0044E158(void *, s32);
extern void func_00453F30(void *, const void *, u32);
extern u32 func_00454480(u32, u32, f32);
extern f32 func_00475FB0(f32, f32, f32);

/* Puts a point at a height. */
static __inline__ void set_height(vu0_q *point, const f32 *z) {
    *point = vu0_set_z(*point, vu0_from_quad(vu0_load_x(*z)));
}

/* Moves a point up. */
static __inline__ void raise(vu0_q *point, f32 z) {
    *point = vu0_add_z(*point, vu0_lit_x(z));
}

/* Takes one of the squares of a texture. */
static __inline__ void set_coords(f32 (*table)[4][2], s32 n) {
    func_00453F30(D_00222C10.coords, table[n], 0x20);
}

/* Three axes at right angles, the first one given. */
static __inline__ void axes_of(vu0_q *m, vu0_q up, vu0_q *axis) {
    if (fabs_asm(vu0_lane_z(up)) < 0.9f) {
        m[0] = up;
        m[1] = vu0_cross_xyz(up, axis[0], up);
        m[2] = vu0_cross_xyz(m[1], m[0], m[1]);
    } else {
        vu0_q xy = vu0_xy_const(0xBF800000, 0);
        vu0_q side = vu0_join(xy, vu0_z_const(0));

        m[0] = up;
        m[1] = vu0_cross_xyz(up, side, up);
        m[2] = vu0_cross_xyz(m[1], m[0], m[1]);
    }
}

/* Makes the two side axes longer. */
static __inline__ void scale_two(vu0_q *m, f32 size) {
    m[1] = vu0_scale_xyz(m[1], vu0_float_x(size));
    m[2] = vu0_scale_xyz(m[2], vu0_float_x(size));
}

/* Turns the three axes of a matrix by a quaternion. */
static __inline__ void turn_axes(vu0_q *m, vu0_q turn) {
    s32 acc;

    m[0] = vu0_spin_acc(m[0], vu0_scale(turn, vu0_root2_x()), acc);
    m[1] = vu0_spin_acc(m[1], vu0_scale(turn, vu0_root2_x()), acc);
    m[2] = vu0_spin_acc(m[2], vu0_scale(turn, vu0_root2_x()), acc);
}

/* The matrix of a square of a size that lies at a point across the first axis. */
static __inline__ void build(vu0_q *m, vu0_q *position, vu0_q up, vu0_q turn, f32 size, vu0_q *work) {
    axes_of(m, up, work);
    scale_two(m, size);
    m[3] = vu0_set_w(*position, vu0_w_bits(0x3F800000));
    turn_axes(m, turn);
}

/* A point moved by the four rows of a matrix. */
static __inline__ void place(vu0_q *out, const vu0_q *m, vu0_q point, vu0_q *result) {
    result[0] = vu0_turn4(point, m);
    *out = result[0];
}

/* Draws an object's shadow on the water below it, fainter the farther away the water is. */
void func_L01_004C79E8(Moby *moby) {
    vu0_q up = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0));
    Vars *vars = moby->vars;

    if (!(vars->fE8 > 0.0f)) {
        return;
    }
    {
        vu0_q work[1];
        vu0_q m[4];
        vu0_q position;
        vu0_q turn;
        f32 fade;
        f32 range;
        f32 size;
        s32 color;
        s32 i;

        range = 20.0f;
        fade = fabs_asm(vu0_lane_z(moby->position) - vars->fE8);
        fade /= range;
        fade = 1.0f < fade ? 1.0f : fade;
        fade = 0.0f > fade ? 0.0f : fade;
        fade = 1.0f - fade;
        func_0044DBE0(&D_00222C10, 0x27);
        func_0044D960(&D_00222C10, 2, 1, 1);
        set_coords(D_003AC8C0, 3);
        color = func_00454480(0x8000FFFF, 0x80000080, fade);
        D_00222C10.colors[0] = color;
        D_00222C10.colors[1] = color;
        D_00222C10.colors[2] = color;
        D_00222C10.colors[3] = color;
        size = func_00475FB0(4.0f, 4.0f, fade);
        position = moby->position;
        set_height(&position, &vars->fE8);
        turn = vu0_axis_quat(up, moby->yaw * 0.5f);
        work[0] = vu0_rotated_axis();
        raise(&position, 0.1f);
        build(m, &position, up, turn, size, work);
        for (i = 0; i < 4; i++) {
            place(&D_00222C10.points[i], m, D_003AC880[i], work);
        }
        func_0044E158(&D_00222C10, 1);
    }
}
