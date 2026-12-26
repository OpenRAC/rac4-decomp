/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    vu0_q v[4];
    s32 color[4];
    f32 uv[8];
    u64 regs[4];
} Quad;

extern vu0_q camera_position;
extern s32 D_00221270;

extern u64 texture_cache_get_tex0(s32, s32);
extern f32 math_atan2(f32, f32);
extern void quad_init_unit_square(Quad *);
extern void matrix_scale_rows(vu0_q *, f32);
extern void gfx_draw_textured_quad(void *, Quad *, vu0_q *, s32);

/* The length of v's x and y. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* The rotation matrix of three angles. */
static __inline__ void euler_rows(vu0_q *rows, const f32 *angle) {
    vu0_q lanes, xy;
    f32 sc[2];
    s32 vf15;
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
    rows[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    rows[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz);
    rows[2] = vu0_join(xy, vu0_z_and_zero(cx * cy));
}

/* v scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q r = v;

    r = vu0_resize_at_slot(&r, length);
    return r;
}

/* Draws a square picture that faces the camera at a point, moved towards the camera by a distance, in one colour with its own
 * opacity, size and roll. */
void draw_camera_facing_sprite(vu0_q position, s32 color, s32 opacity, s32 texture, s32 blend, f32 size, f32 roll, f32 nearer) {
    Quad quad;
    vu0_q rows[4];
    f32 angles[4];
    vu0_q way;
    f32 pitch, yaw;

    {
        s32 n;

        for (n = 3; n != -1; n--) {
        }
    }
    quad_init_unit_square(&quad);
    quad.regs[1] = texture_cache_get_tex0(texture, 1);
    quad.regs[0] = 0;
    quad.regs[2] = 0xFF9000000260;
    quad.regs[3] = ((s64)blend << 2) | 0x8000000040;
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = color + (opacity << 24);
    way = vu0_sub_xyz(camera_position, position);
    pitch = -math_atan2(length_xy(vu0_sub_xyz(position, camera_position)), vec_z(way));
    yaw = math_atan2(vec_x(way), vec_y(way));
    angles[0] = roll;
    angles[1] = pitch;
    angles[2] = yaw;
    angles[3] = 0;
    vu0_store_unit(&rows[3]);
    euler_rows(rows, angles);
    rows[3] = vu0_add_xyz(position, resized(vu0_sub_xyz(camera_position, position), nearer));
    ((f32 *)&rows[3])[3] = 1.0f;
    matrix_scale_rows(quad.v, size);
    gfx_draw_textured_quad(&D_00221270, &quad, rows, 0);
}
