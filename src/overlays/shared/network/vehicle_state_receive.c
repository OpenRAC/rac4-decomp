/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct { u8 flags; u8 pad1[3]; s32 uid; s32 time; s16 dir[3]; s16 pos[3]; } Msg;
typedef struct { u8 pad[0x10]; vu0_q pos; } Moby;
typedef struct {
    u8 pad0[0x210]; vu0_q v210; f32 dir[3]; u8 pad22C[0x240 - 0x22C]; f32 aim[3];
    u8 pad24C[0x290 - 0x24C]; vu0_q v290; vu0_q v2A0; Moby *moby; u8 pad2B4[0x2C0 - 0x2B4];
    s32 time; s32 aimTime; u8 pad2C8[0x2D8 - 0x2C8]; s32 flags; u8 pad2DC[0x2E1 - 0x2DC]; u8 b2E1;
    u8 pad2E2[0x2F4 - 0x2E2]; s32 blend;
} Vehicle;
/* One packed number in a quadword of its own. */
typedef union { s16 s; u16 u; u8 raw[16]; } Packed;
extern Vehicle *vehicle_find_mp_menu(s32);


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

/* Applies a received vehicle state message: an aim-only message stores the aim, otherwise it stores the target position and angles and marks them new, to snap (flag 1) or blend over 30 frames (flag 2). */
void vehicle_state_receive(Msg *msg) {
    Vehicle *vehicle = vehicle_find_mp_menu(msg->uid);
    s32 flags;

    if (vehicle == 0) {
        return;
    }
    if (msg->time < vehicle->time) {
        return;
    }
    if (msg->flags & 4) {
        vehicle->aim[0] = msg->dir[0] * 0.00019174759848f;
        vehicle->aim[1] = msg->dir[1] * 0.00019174759848f;
        vehicle->aim[2] = msg->dir[2] * 0.00019174759848f;
        vehicle->aimTime = msg->time;
        return;
    }
    if (msg->flags & 8) {
        vehicle->b2E1 = 1;
    } else {
        vehicle->b2E1 = 0;
    }
    {
        vu0_q pos;

        pos = unpack_point(msg->pos[0], msg->pos[1], msg->pos[2]);
        flags = vehicle->flags;
        vehicle->v210 = pos;
        vehicle->dir[0] = msg->dir[0] * 0.00019174759848f;
        vehicle->dir[1] = msg->dir[1] * 0.00019174759848f;
        vehicle->dir[2] = msg->dir[2] * 0.00019174759848f;
        vehicle->time = msg->time;
        vehicle->flags = flags | 1;
        if (msg->flags & 1) {
            vehicle->flags = flags | 0x11;
        } else if (msg->flags & 2) {
            vehicle->blend = 30;
            vehicle->v290 = vehicle->moby->pos;
            vehicle->v2A0 = vu0_sub_xyz(pos, vehicle->moby->pos);
            vehicle->flags = flags | 3;
        } else {
            vehicle->flags = flags | 1;
        }
    }
}
