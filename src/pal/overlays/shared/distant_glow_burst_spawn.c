/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

/* What the falling object keeps: its size, its speed and the frames until it starts. */
typedef struct {
    f32 full_size;
    f32 current_size;
    f32 size_rate;
    s16 glow_kind;
    s16 sound_delay;
} GlowBurstVars;

/* A moby: place, matrix, angles and the data of its class. */
typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x30 - 0x20];
    u8 f30;
    u8 f31;
    s16 f32_;
    u16 flags;
    u8 pad36[0xAC - 0x36];
    GlowBurstVars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

/* A player; only the place is read. */
typedef struct {
    vu0_q position;
    u8 pad10[0x460];
} Player;

/* The settings of a kind of object; f24 scales its distance. */
typedef struct {
    u8 pad00[0x24];
    f32 distance_scale;
} GlowKind;

extern s32 *hero_count_ptr;
/* A count of frames. */
typedef struct {
    s32 n;
} Count;

extern Count current_level;
extern vu0_q camera_view_axes[4];
extern Player view_cameras[];
extern GlowKind effect_glow_kinds[];
extern Moby *moby_spawn_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_below_pal(s32);
extern f32 math_atan2_pal(f32, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern void func_00474368(void *, s32, s32);

/* The rows of a moby's matrix from its three angles. */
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

/* Sets three angles. */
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

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* A short number of its own. */
typedef struct {
    s16 n;
} Short;

/* The nearest number from 0 to 3. */
static __inline__ s16 to_kind(s32 n) {
    Short r;

    r.n = n;
    if (r.n > 3) r.n = 3;
    if (r.n < 0) r.n = 0;
    return r.n;
}

/* The nearest number from 1 to 50. */
static __inline__ s16 to_wait(s32 n) {
    Short r;

    r.n = n;
    if (r.n > 50) r.n = 50;
    if (r.n < 1) r.n = 1;
    return r.n;
}

/* Puts an object of a kind around a random player, far out and mostly on the side the camera looks to, and sets the frames
 * until it starts. offset is read before it is set, as on the disc: only its w is left. */
Moby *distant_glow_burst_spawn(s32 kind, s32 at_once, f32 height, f32 size, f32 scale) {
    Moby *moby;
    GlowBurstVars *vars;
    f32 near, far, heading, spread, t;
    vu0_q offset;

    moby = moby_spawn_pal(0x2620, 0x10);
    if (moby == 0) {
        return 0;
    }
    moby->flags |= 0x101;
    moby->f31 = 0;
    moby->f30 = 0xFF;
    vars = moby->vars;
    near = rand_range_pal(0.0f, 1.0f);
    far = 1.2f - near * near;
    near = 1.0f - near * near;
    moby->position = view_cameras[rand_below_pal(*hero_count_ptr)].position;
    heading = math_atan2_pal(vec_x(camera_view_axes[0]), vec_y(camera_view_axes[0]));
    t = vu0_lane_z(camera_view_axes[0]);
    if (t > 0.8f) {
        far = near * 100.0f;
        spread = 3.14159274f;
    } else if (t < 0.3f) {
        far = far * 300.0f;
        spread = 0.61086524f;
    } else {
        t = (t - 0.3f) * 2.0f;
        far = lerp_float_pal(far, near, t);
        far *= lerp_float_pal(300.0f, 100.0f, t);
        spread = lerp_float_pal(0.61086524f, 3.14159274f, t * t * t * t);
    }
    far *= effect_glow_kinds[kind].distance_scale;
    set_level(&offset, angle_add_pal(heading, rand_range_pal(-spread, spread)), far);
    moby->position = vu0_add_xyz(moby->position, offset);
    moby->position = vu0_set_z(moby->position, vu0_float_x(height));
    set_angle(moby->angle, 0.0f, -1.57079637f, 0.0f);
    euler_moby(moby, moby->angle);
    moby->angle[2] = rand_angle_pal();
    vars->glow_kind = kind;
    vars->glow_kind = to_kind(kind);
    vars->full_size = size;
    vars->current_size = 0.0f;
    vars->size_rate = scale;
    if (at_once || size * 0.8f > rand_range_pal(vars->current_size, 1.0f)) {
        s32 wait;
        f32 rest = length(offset) - 300.0f;

        rest = rest > 0.0f ? rest : 0.0f;
        wait = (s32)(rest * 0.05f);
        vars->sound_delay = wait;
        vars->sound_delay = to_wait(wait);
        if ((current_level.n - 1) % 20 == 11 && (at_once || rand_range_pal(0.0f, 1.0f) < 0.05f)) {
            vars->sound_delay = vars->sound_delay > 25 ? 25 : vars->sound_delay;
        }
    } else {
        vars->sound_delay = 0;
    }
    func_00474368(moby, 1, -1);
    return moby;
}
