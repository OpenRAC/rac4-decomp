/* cflags: @divpad -G16 -ffast-math -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    u8 p0[0x10];
    vu0_q position;
    u8 p20[0xC0 - 0x20];
    vu0_q rows[3];
    Vec4 rotation;
} Moby;

typedef struct {
    u8 p0[0x1C8];
    f32 turn;
} HoverbikeVars;

extern vu0_q hoverbike_collision_corners[];
extern f32 hoverbike_corner_radii[];
vu0_q *hoverbike_collision_corners_ptr = hoverbike_collision_corners;
s32 hoverbike_turn_test_corners[4] = { 0, 1, 4, 7 };

extern f32 angle_add(f32, f32);
extern f32 collision_sweep_sphere(vu0_q, vu0_q, s32, s32, f32);

/* The rotation matrix of three angles. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q lanes, xy;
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
    m[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    m[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz);
    m[2] = vu0_join(xy, vu0_z_and_zero(cx * cy));
}

/* Turns a vehicle about its z axis by the wanted step, as far as four balls at its corners can move without hitting
 * anything. A step that is cut short ends the turn. */
void hoverbike_turn_with_collision(Moby *moby, HoverbikeVars *vars) {
    Vec4 angles;
    vu0_q matrix[3];
    f32 part = 1.0f;
    f32 hit;
    s32 i;

    angles = moby->rotation;
    angles.z = angle_add(angles.z, vars->turn);
    euler_basis(matrix, &angles.x);
    for (i = 0; i < 4; i++) {
        s32 corner = hoverbike_turn_test_corners[i];
        vu0_q point = hoverbike_collision_corners_ptr[corner];
        vu0_q *rows = moby->rows;
        vu0_q from, to;
        s32 acc;

        from = vu0_turn_point_acc(point, rows[0], rows[1], rows[2], moby->position, acc);
        to = vu0_turn_point_acc(point, matrix[0], matrix[1], matrix[2], moby->position, acc);
        hit = collision_sweep_sphere(from, to, 0x2006, 0, hoverbike_corner_radii[corner]);
        if (hit < part) {
            part = hit;
        }
    }
    if (part < 1.0f) {
        moby->rotation.z = angle_add(moby->rotation.z, vars->turn * part * 0.99f);
        vars->turn = 0.0f;
    } else {
        moby->rotation.z = angle_add(moby->rotation.z, vars->turn);
    }
}
