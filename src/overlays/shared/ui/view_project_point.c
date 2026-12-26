/* cflags: -mvu0-use-vf0-vf13 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x1A0];
    vu0_q center;
    u8 pad1B0[0x220 - 0x1B0];
    f32 zoom;
} ViewSettings;

extern vu0_q camera_position_l00_menu[];
extern ViewSettings view_projection_state;

/* v with its x and y scaled by s.x. */
static __inline__ vu0_q scale_xy(vu0_q v, vu0_q s) {
    __asm__("vmulx.xy %0, %0, %1x" : "+j"(v) : "j"(s));
    return v;
}

/* Where a point of the world stands on the screen: x and y in sixteenths of a pixel, z in 1/1024. The point before
 * the division is stored and not read again, as on the disc (sqc2 to 0x80 of the stack). */
vu0_q view_project_point(vu0_q point) {
    vu0_q m[4];
    vu0_q out[4];
    const vu0_q *eye = camera_position_l00_menu;
    const vu0_q *view = eye - 16;
    vu0_q at[1];
    vu0_q scale, r, x, y, z, w;
    s32 acc;

    m[3] = vu0_copy(vu0_unit_r());
    m[2] = vu0_rotate_lanes(m[3]);
    m[1] = vu0_rotate_lanes(m[2]);
    m[0] = vu0_rotate_lanes(m[1]);
    scale = vu0_const_x(0xC4800000);
    m[3] = vu0_set_w(vu0_scale_xyz(eye[0], scale), vu0_w_const(0x3F80));
    x = view[0];
    y = view[1];
    z = view[2];
    w = view[3];
    out[0] = vu0_turn4_row(m[0], x, y, z, w, acc);
    out[1] = vu0_turn4_row(m[1], x, y, z, w, acc);
    out[2] = vu0_turn4_row(m[2], x, y, z, w, acc);
    out[3] = vu0_turn4_row(m[3], x, y, z, w, acc);
    r = vu0_scale_xyz(point, vu0_const_x(0x44800000));
    r = vu0_set_w(r, vu0_unit_r());
    r = vu0_turn4_row(r, out[0], out[1], out[2], out[3], acc);
    at[0] = r;
    r = scale_xy(r, vu0_float_x(view_projection_state.zoom / vec_w(r)));
    r = vu0_add_xy(r, view_projection_state.center);
    r = scale_xy(r, vu0_const_x(0x41800000));
    r = vu0_scale_z(r, vu0_const_x(0x3A800000));
    return r;
}
