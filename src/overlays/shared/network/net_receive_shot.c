/* cflags: -mvu0-use-vf0-vf2 -fno-expensive-optimizations */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    s16 aim[3];
    u8 pad6[2];
    s32 remote_time;
    s32 shooter_id;
    s32 target_id;
    s32 remote_id;
    u8 kind;
    u8 weapon;
    u8 pad1A[2];
} Message;

extern void copy_aligned(void *, const void *, u32);
extern void shot_apply_net_event(Message *);
extern s32 shot_register(s32, s32, s32, s32, s32, s32, s32, vu0_q *, s32);

typedef union {
    s16 value;
    u16 bits;
    u8 pad[16];
} Wide;

static __inline__ vu0_q unpack_place(s16 x, s16 y, s16 z) {
    Wide wx, wy, wz;

    wx.value = x;
    wy.value = y;
    wz.value = z;
    {
        f32 fx = wx.bits * 0.015625f;
        f32 fy = wy.bits * 0.015625f;
        f32 fz = wz.bits * 0.015625f;
        return vu0_join(vu0_quad_floats(fx, fy), vu0_pair_mixed(fz, 1.0f));
    }
}

/* Unpacks a received shot message, whose aim is given as a point or as two angles and a
   distance, and starts the shot. Kind 0xE goes to `shot_apply_net_event` instead. Returns the message
   size. */
s32 net_receive_shot(s32 a0, s32 a1, s32 a2, const void *packet) {
    Message message;
    s32 shot_kind;

    copy_aligned(&message, packet, sizeof(message));
    shot_kind = message.kind;
    if (shot_kind == 0xE) {
        shot_apply_net_event(&message);
    } else {
        vu0_q point;
        s32 polar;

        if (shot_kind & 0x80) {
            f32 pitch, yaw, distance;
            s32 vf15;
            f32 x, y, z, flat, pair[2];

            message.kind = shot_kind & 0x7F;
            pitch = message.aim[0] * 0.0001917476f;
            yaw = message.aim[1] * 0.0001917476f;
            distance = message.aim[2] * 7.629395e-05f;
            vu0_sin_cos(pitch, pair, vf15);
            z = pair[0];
            flat = pair[1];
            vu0_sin_cos(yaw, pair, vf15);
            y = pair[0] * flat;
            x = pair[1] * flat;
            {
                vu0_q xy = vu0_quad_floats(x, y);
                vu0_q zw = vu0_pair_mixed(z, 0);
                point = vu0_scale_xyz(vu0_join(xy, zw), vu0_float_x(distance));
            }
            polar = 1;
        } else {
            point = unpack_place(message.aim[0], message.aim[1], message.aim[2]);
            polar = 0;
        }
        shot_register(message.shooter_id, message.target_id, message.kind, 0, message.weapon, message.remote_id, message.remote_time, &point, polar);
    }
    return sizeof(message);
}
