/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

/* A packed shot message, 0x1C bytes. */
typedef struct {
    s16 place[3];
    s16 pad6;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    u8 kind;
    u8 f19;
    u8 pad1A[2];
} Msg;

/* One packed number in a quadword of its own. */
typedef union {
    s16 s;
    u16 u;
    u8 raw[16];
} Packed;

extern void copy_aligned(void *, const void *, u32);
extern void shot_apply_net_event(Msg *);
extern void shot_register(s32, s32, s32, s32, s32, s32, s32, vu0_q *, s32);

/* The three packed numbers are written to memory as signed halves and read back as unsigned ones. */
static __inline__ vu0_q unpack_point(s16 a, s16 b, s16 c) {
    Packed x, y, z;
    f32 fx, fy, fz;

    x.s = a;
    y.s = b;
    z.s = c;
    fx = x.u * 0.015625f;
    fy = y.u * 0.015625f;
    fz = z.u * 0.015625f;
    return vu0_join(vu0_quad_floats(fx, fy), vu0_pair_mixed(fz, 1.0f));
}

/* The direction with a pitch and a yaw. */
static __inline__ vu0_q direction(f32 pitch, f32 yaw) {
    f32 sc[2];
    s32 vf15;
    f32 sp, cp, sy, cy;
    vu0_q lanes;

    lanes = vu0_call_c60(pitch, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sp = sc[0];
    cp = sc[1];
    lanes = vu0_call_c60(yaw, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    return vu0_join(vu0_quad_floats(cy * cp, sy * cp), vu0_z_and_zero(sp));
}

/* Reads a received shot message, with a point or a direction and its length, and passes the shot on. Returns its size. */
s32 net_receive_shot(s32 arg0, s32 arg1, s32 arg2, void *data) {
    Msg msg;
    vu0_q place;
    s32 is_way;

    copy_aligned(&msg, data, sizeof(Msg));
    if (msg.kind == 0xE) {
        shot_apply_net_event(&msg);
    } else {
        if (msg.kind & 0x80) {
            msg.kind &= 0x7F;
            place = vu0_scale_xyz(direction(msg.place[0] * 0.000191747604f, msg.place[1] * 0.000191747604f),
                                  vu0_float_x(msg.place[2] * 9.15527417e-05f));
            is_way = 1;
        } else {
            place = unpack_point(msg.place[0], msg.place[1], msg.place[2]);
            is_way = 0;
        }
        shot_register(msg.fC, msg.f10, msg.kind, 0, msg.f19, msg.f14, msg.f8, &place, is_way);
    }
    return sizeof(Msg);
}
