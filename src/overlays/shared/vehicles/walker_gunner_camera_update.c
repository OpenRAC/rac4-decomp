/* cflags: @divpad -mvu0-use-vf0-vf5 -G16 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q center;
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad0[0x2BC];
    s32 gunner;
} Seat;

typedef struct {
    u8 pad0[0x2E0];
    Seat *vehicle;
    u8 pad2E4[0x40];
    f32 yaw;
    f32 look_pitch;
} Vars;

typedef struct {
    f32 v[3];
} Angles;

extern vu0_q walker_gunner_view_offsets[3];
extern vu0_q walker_gunner_camera_back_vectors[3];
vu0_q *walker_gunner_camera_offsets = walker_gunner_view_offsets;
vu0_q *walker_gunner_camera_backs = walker_gunner_camera_back_vectors;
f32 walker_gunner_camera_pitches[3] = {0.2617994f, 0.17453292f, 0.08726646f};
f32 walker_gunner_camera_pitch_offsets[3] = {0.20943952f, 0.034906585f, 0.17453292f};

extern s32 func_L00_006A9E60(void);
extern f32 lerp_float(f32, f32, f32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern f32 angle_add(f32, f32);
extern void walker_seat_camera_update(Moby *, Vars *, vu0_q, vu0_q, f32 *, s32);

/* A vector (x, y, z) built from three floats. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Three rows from three angles. */
static __inline__ void euler_rows(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q lanes;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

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

/* Moves the camera of a taken seat to its place for the angle at which it looks up or down. */
void walker_gunner_camera_update(Moby *moby, Vars *vars) {
    f32 angles[3];
    vu0_q m[4];
    vu0_q offset;
    vu0_q back;
    f32 pitch_offset;
    f32 blend;
    s32 acc;
    u32 rows_at;
    const vu0_q *rows;

    if (vars->vehicle->gunner == 0) {
        return;
    }
    if (vars->look_pitch < 0.0f) {
        blend = vars->look_pitch / -0.52359879f;
        if (func_L00_006A9E60()) {
            pitch_offset = lerp_float(walker_gunner_camera_pitch_offsets[1], walker_gunner_camera_pitch_offsets[0], blend);
        } else {
            pitch_offset = lerp_float(walker_gunner_camera_pitches[1], walker_gunner_camera_pitches[0], blend);
        }
        back = vector_lerp(walker_gunner_camera_backs[1], walker_gunner_camera_backs[0], blend);
        offset = vector_lerp(walker_gunner_camera_offsets[1], walker_gunner_camera_offsets[0], blend);
    } else {
        blend = vars->look_pitch / 0.52359879f;
        if (func_L00_006A9E60()) {
            pitch_offset = lerp_float(walker_gunner_camera_pitch_offsets[1], walker_gunner_camera_pitch_offsets[2], blend);
        } else {
            pitch_offset = lerp_float(walker_gunner_camera_pitches[1], walker_gunner_camera_pitches[2], blend);
        }
        back = vector_lerp(walker_gunner_camera_backs[1], walker_gunner_camera_backs[2], blend);
        offset = vector_lerp(walker_gunner_camera_offsets[1], walker_gunner_camera_offsets[2], blend);
    }
    angles[0] = 0.0f;
    angles[1] = angle_add(vars->look_pitch, pitch_offset);
    angles[2] = vars->yaw;
    euler_rows(m, angles);
    {
        vu0_q placed[1];

        rows_at = (u32)moby->basis;
        rows = (const vu0_q *)rows_at;
        vu0_store_unit(&m[3]);
        m[3] = vu0_turn_acc(offset, rows, acc);
        m[3] = vu0_set_w(m[3], vu0_w_bits(0x3F800000));
        placed[0] = vu0_turn4_row(back, m[0], m[1], m[2], m[3], acc);
        walker_seat_camera_update(moby, vars, vu0_add_xyz(moby->position, m[3]), placed[0], angles, 0);
    }
}
