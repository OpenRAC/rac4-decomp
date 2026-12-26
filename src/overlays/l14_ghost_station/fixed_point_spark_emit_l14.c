/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_14.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 spinning_shell_draw_callbacks[8];
extern s32 game_frame_count[1];
extern u8 D_00222628[8];
extern u8 D_002234D0[8];
extern u8 D_00222620[8];

extern void spinning_shell_draw_l14(void *);
extern void callback_list_append(void *, void (*)(void *), void *);
extern s32 effect_sphere_is_visible(void *, vu0_q *, f32, f32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern s32 rand_int(s32, s32);
extern void ribbon_moby_request_spawn(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, s32, s32, s32);

/* Builds the vector (x, y, z, 0). */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Fills the three rows of the rotation matrix of three angles. */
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

/* Joins two vector halves into one quadword. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Writes v turned by the matrix m. */
static __inline__ void turn_in(vu0_q *out, vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    *out = r[0];
}

/* Adds the xyz of offset to v. */
static __inline__ void move_by(vu0_q *v, vu0_q offset) {
    *v = vu0_add_xyz(*v, offset);
}

/* Stores three angles and clears the fourth word. */
static __inline__ void set_angles(f32 *angle, f32 x, f32 y, f32 z) {
    angle[0] = x;
    angle[1] = y;
    angle[2] = z;
    ((s32 *)angle)[3] = 0;
}

/* Adds a spark between two points with the given lifetime. */
static __inline__ void throw_spark(vu0_q *end, vu0_q *start, s32 life) {
    ribbon_moby_request_spawn(D_00222620, end, start, life, 2, 0, 0, 0, 0, -0x7FC0);
}

/* Now and then throws a spark from a fixed point, in a random direction. */
void fixed_point_spark_emit_l14(void *owner) {
    f32 angle[4];
    vu0_q m[4];
    vu0_q pos, start, end;
    f32 angle_x, angle_y, angle_z;

    callback_list_append(spinning_shell_draw_callbacks, spinning_shell_draw_l14, owner);
    if (game_frame_count[0] % 10 == 0) {
        pos = join(vu0_xy_const(0x434BB5C3, 0x445ABF5C), vu0_z_const(0x43B695C3));
        if (effect_sphere_is_visible(D_00222628, &pos, 64.0f, 10.0f) == 1) {
            angle_x = rand_range(0.61086524f, 0.9599311f);
            angle_y = rand_range(0.61086524f, 0.9599311f);
            angle_z = rand_range(0.61086524f, 0.9599311f);
            set_angles(angle, angle_x, angle_y, angle_z);
            euler_basis(m, angle);
            vu0_store_axis(&m[3]);
            {
                f32 turn = rand_angle();
                f32 lift = rand_angle();
                vu0_q v = vector_from_angles(D_002234D0, 9.5f, turn, lift * 0.5f + 1.5707964f);

                turn_in(&start, v, m);
                end = v;
                move_by(&end, pos);
                move_by(&start, pos);
            }
            throw_spark(&end, &start, rand_int(0x23, 0x3C));
        }
    }
}
