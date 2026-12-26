/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_11.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 pad10[0x40];
} Trail;

typedef struct {
    vu0_q target;
    vu0_q velocity;
    vu0_q f20;
    vu0_q up;
    vu0_q side;
    vu0_q front;
    f32 f60;
    u8 pad64[0xC];
    vu0_q points[0x18];
    Trail trail;
    u8 f240[0x20];
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 f31;
    s16 f32_;
    u16 flags;
    u8 pad36[0xAC - 0x36];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct {
    vu0_q position;
    u8 pad10[0x460];
} Player;

typedef struct {
    s32 f[4];
} Style;

extern s32 *hero_count_ptr;
extern u8 D_00221388[4];
extern vu0_q D_00229CE0[4];
extern Player D_00230380[];
extern Style meteor_trail_style_l11[1];
extern Moby *moby_spawn_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_below_pal(s32);
extern f32 math_atan2_pal(f32, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern void func_004534E0(void *, vu0_q, Trail *, Style *, vu0_q *, s32, u8 *);
extern void func_00474368(void *, s32, s32);

static __inline__ void euler_moby(Moby *moby, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    moby->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    moby->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    moby->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

static __inline__ void set_angle(f32 *angle, f32 x, f32 y, f32 z) {
    angle[0] = x;
    angle[1] = y;
    angle[2] = z;
}

/* The level vector of a length at an angle. */
static __inline__ vu0_q at_angle(f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;

    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0));
}

/* Sets x, y and z of v to such a vector. */
static __inline__ void set_level(vu0_q *v, f32 angle, f32 length) {
    *v = vu0_set_xyz(*v, at_angle(angle, length));
}

/* Drops a meteor from the sky: far from a random player, on the side the camera looks to, at a random slant; its trail starts
 * with it. offset is read before it is set, as on the disc: only its w is left. */
Moby *meteor_spawn(void) {
    Moby *moby;
    Vars *vars;
    f32 near, far, heading, spread, t;
    vu0_q offset, flat, size;

    moby = moby_spawn_pal(0x26EE, 0x260);
    if (moby == 0) {
        return 0;
    }
    moby->flags |= 0x101;
    moby->f31 = 0;
    moby->f30 = 0xFF;
    vars = moby->vars;
    near = rand_range_pal(0.0f, 1.0f);
    far = 1.05f - near * near;
    near = 1.0f - near * near;
    moby->position = D_00230380[rand_below_pal(*hero_count_ptr)].position;
    heading = math_atan2_pal(vec_x(D_00229CE0[0]), vec_y(D_00229CE0[0]));
    t = vu0_lane_z(D_00229CE0[0]);
    if (t > 0.8f) {
        far = near * 200.0f;
        spread = 3.14159274f;
    } else if (t < 0.3f) {
        far = far * 600.0f;
        spread = 0.785398185f;
    } else {
        t = (t - 0.3f) * 2.0f;
        far = lerp_float_pal(far, near, t);
        far *= lerp_float_pal(600.0f, 200.0f, t);
        spread = lerp_float_pal(0.785398185f, 3.14159274f, t * t * t * t);
    }
    set_level(&offset, angle_add_pal(heading, rand_range_pal(-spread, spread)), far);
    moby->position = vu0_add_xyz(moby->position, offset);
    moby->position = vu0_set_z(moby->position, vu0_const_x(0x43960000));
    {
        f32 angle[4];
        vu0_q basis[3];

        angle[0] = rand_angle_pal();
        angle[1] = 1.04719758f;
        angle[2] = 0.0f;
        angle[3] = 0.0f;
        euler_basis(basis, angle);
        vars->velocity = vu0_scale_xyz(basis[0], vu0_const_x(0x40A00001));
        flat = vu0_set_z(basis[0], vu0_const_x(0x00000000));
        moby->position = vu0_sub_xyz(moby->position, vu0_scale_xyz(flat, vu0_const_x(0x42C80000)));
        vars->target = vu0_add_xyz(moby->position, vu0_scale_xyz(basis[0], vu0_float_x(100.0f / vec_z(basis[0]))));
        size = vu0_const_x(0x40800000);
        vars->up = vu0_scale_xyz(basis[2], size);
        vars->side = vu0_scale_xyz(basis[1], size);
        vars->front = vu0_scale_xyz(basis[0], vu0_const_x(0x41C80000));
    }
    set_angle(moby->angle, 0.0f, -1.57079637f, 0.0f);
    euler_moby(moby, moby->angle);
    moby->angle[2] = rand_angle_pal();
    vars->f60 = 0.0f;
    func_004534E0(D_00221388, moby->position, &vars->trail, meteor_trail_style_l11, vars->points, 0x18, vars->f240);
    func_00474368(moby, 1, -1);
    return moby;
}
