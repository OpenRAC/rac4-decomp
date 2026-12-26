/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    vu0_q axes[3];    /* 0x00 */
    vu0_q position;   /* 0x30 */
    u8 pad40[0x3E];
    s16 f7E;          /* 0x7E */
    u8 pad80[6];
    s16 f86;          /* 0x86 */
    u8 pad88[2];
    s16 f8A;          /* 0x8A */
} CameraObject;

typedef struct {
    u8 pad0[0x50];
    CameraObject *obj;      /* 0x50 */
    u8 pad54[0x190 - 0x54];
    vu0_q pos;        /* 0x190 */
    f32 angles[3];    /* 0x1A0 */
    u8 pad1AC[0x2B3 - 0x1AC];
    u8 transition_kind;          /* 0x2B3 */
    u8 pad2B4[0x2C8 - 0x2B4];
    f32 f2C8;         /* 0x2C8 */
    u8 pad2CC[0x2D8 - 0x2CC];
    f32 f2D8;         /* 0x2D8 */
    u8 pad2DC[0x470 - 0x2DC];
} Camera;

extern Camera cameras[];
extern void camera_start_exit(s32 player);

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void set_rows(vu0_q *rows, const f32 *rot) {
    f32 t[2];
    f32 sa, ca, sb, cb, sc, cc, ss, cs;
    s32 vf15;
    vu0_q q0, q1, q2;

    q0 = vu0_call_c60(rot[0], vf15);
    q1 = vu0_call_c60(rot[1], vf15);
    q2 = vu0_call_c60(rot[2], vf15);
    t[0] = vec_x(q0);
    t[1] = vec_x(__builtin_prot3w(q0));
    sa = t[0];
    ca = t[1];
    t[0] = vec_x(q1);
    t[1] = vec_x(__builtin_prot3w(q1));
    sb = t[0];
    cb = t[1];
    t[0] = vec_x(q2);
    t[1] = vec_x(__builtin_prot3w(q2));
    sc = t[0];
    cc = t[1];
    ss = sa * sb;
    cs = ca * sb;
    vu0_store_axis(&rows[3]);
    rows[0] = make_row(cb * cc, cb * sc, -sb);
    rows[1] = make_row(cc * ss - ca * sc, ca * cc + ss * sc, cb * sa);
    rows[2] = make_row(cs * cc + sa * sc, -cc * sa + cs * sc, ca * cb);
}

static __inline__ vu0_q resize(vu0_q v, f32 length) {
    vu0_q r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 bits;

    weight = vu0_ones();
    scale = vu0_move_x(length);
    r = v;
    product = vu0_square(r);
    sum = vu0_sum_slot_xyz(product, weight, &saved[0]);
    __asm__("vrsqrt Q, %1x, %2x\n\tqmfc2.ni %0, %2" : "=r"(bits) : "j"(scale), "j"(sum));
    saved[0] = sum;
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

/* Ends the current camera mode of a player, leaving the camera object in the state asked for. */
void camera_end_scripted_mode(s32 player, s32 state) {
    vu0_q m[4];
    Camera *camera = &cameras[player];
    CameraObject *camera_object = camera->obj;
    vu0_q up, back, pos;

    if (camera_object->f86 != 5) {
        return;
    }
    camera_start_exit(player);
    switch (state) {
    case 0:
        set_rows(m, camera->angles);
        camera_object->axes[0] = m[0];
        camera_object->axes[1] = m[1];
        camera_object->axes[2] = m[2];
        back = resize(m[0], -1.0f);
        up = resize(m[2], 1.2f);
        pos = vu0_add_xyz(camera->pos, up);
        camera_object->position = pos;
        pos = vu0_add_xyz(pos, back);
        camera_object->position = pos;
        camera->obj->f8A = 1;
        break;
    case 1:
        camera_object->f7E = 3;
        break;
    case 2:
        camera->transition_kind = 0;
        camera_object->f7E = 2;
        cameras[player].f2D8 = 0.018f;
        cameras[player].f2C8 = 0.018f;
        break;
    case 3:
        camera_object->f7E = 4;
        break;
    case 4:
        camera->transition_kind = 0;
        camera_object->f7E = 5;
        cameras[player].f2D8 = 0.018f;
        cameras[player].f2C8 = 0.018f;
        break;
    }
}
