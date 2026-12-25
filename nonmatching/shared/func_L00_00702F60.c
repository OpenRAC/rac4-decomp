/* Not matching yet: BYTES 126/476 (39 words differ) (tools/try_func.py func_L00_00702F60 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s16 f0[3];
    u8 pad6[2];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    u8 f18;
    u8 f19;
    u8 pad1A[2];
} Message;

extern void func_00453718(void *, const void *, u32);
extern void func_L00_0057E288(Message *);
extern s32 func_L00_006F6A68(s32, s32, s32, s32, s32, s32, s32, vu0_q *, s32);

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

/* Unpacks a message about an effect, whose place is given as a point or as two angles and a distance, and starts the effect. */
s32 func_L00_00702F60(s32 a0, s32 a1, s32 a2, const void *data) {
    Message message;

    func_00453718(&message, data, sizeof(message));
    if (message.f18 == 0xE) {
        func_L00_0057E288(&message);
    } else {
        vu0_q point;
        s32 polar;

        if (message.f18 & 0x80) {
            f32 pitch, yaw, distance;
            s32 vf15;
            f32 x, y, z, flat, pair[2];

            message.f18 &= 0x7F;
            pitch = message.f0[0] * 0.0001917476f;
            yaw = message.f0[1] * 0.0001917476f;
            distance = message.f0[2] * 7.629395e-05f;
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
            point = unpack_place(message.f0[0], message.f0[1], message.f0[2]);
            polar = 0;
        }
        func_L00_006F6A68(message.fC, message.f10, message.f18, 0, message.f19, message.f14, message.f8, &point, polar);
    }
    return sizeof(message);
}
