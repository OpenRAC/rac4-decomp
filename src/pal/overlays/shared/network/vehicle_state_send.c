/* cflags: -ffast-math */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
typedef struct {
    u8 flags;
    int uid, time;
    s16 angle[3];
    u16 pos[3];
    u8 pad[8];
    u16 tmp;
} Msg;
extern f32 angle_wrap_floor(f32);
extern void vehicle_state_dme_send(Msg *);
/* Sends a vehicle state message. The aim-only form packs the angles at +0x230; the other packs
   the position at +0x1F0 in 1/64 units, clamped to 0..1024, and the angles at +0x200. Angles are
   16-bit fractions of a turn. */
void vehicle_state_send(u8 *vehicle, int time, int snap, int blend, int aim_only) {
    Msg msg __attribute__((aligned(16)));
    if (aim_only) {
        msg.angle[0] = ((int)(angle_wrap_floor(*(f32 *)(vehicle + 0x230)) * 5215.18896f) << 16) >> 16;
        msg.angle[1] = ((int)(angle_wrap_floor(*(f32 *)(vehicle + 0x234)) * 5215.18896f) << 16) >> 16;
        msg.angle[2] = (int)(angle_wrap_floor(*(f32 *)(vehicle + 0x238)) * 5215.18896f);
    } else {
        vu0_q v = *(vu0_q *)(vehicle + 0x1f0);
        f32 x, y, z;
        x = vec_x(v);
        x = x > 1024.0f ? 1024.0f : x;
        x = x < 0.0f ? 0.0f : x;
        msg.tmp = ((u32)(int)(x * 64.0f) << 16) >> 16;
        msg.pos[0] = msg.tmp;
        y = vec_y(v);
        y = y > 1024.0f ? 1024.0f : y;
        y = y < 0.0f ? 0.0f : y;
        msg.tmp = ((u32)(int)(y * 64.0f) << 16) >> 16;
        msg.pos[1] = msg.tmp;
        z = vec_z(v);
        z = z > 1024.0f ? 1024.0f : z;
        z = z < 0.0f ? 0.0f : z;
        msg.tmp = ((u32)(int)(z * 64.0f) << 16) >> 16;
        msg.pos[2] = msg.tmp;
        msg.angle[0] = ((int)(angle_wrap_floor(*(f32 *)(vehicle + 0x200)) * 5215.18896f) << 16) >> 16;
        msg.angle[1] = ((int)(angle_wrap_floor(*(f32 *)(vehicle + 0x204)) * 5215.18896f) << 16) >> 16;
        msg.angle[2] = (int)(angle_wrap_floor(*(f32 *)(vehicle + 0x208)) * 5215.18896f);
    }
    msg.uid = *(int *)vehicle;
    msg.time = time;
    if (snap)
        msg.flags = 1;
    else if (aim_only)
        msg.flags = 4;
    else
        msg.flags = 0;
    if (vehicle[0x2e0])
        msg.flags |= 8;
    if (blend)
        msg.flags |= 2;
    vehicle_state_dme_send(&msg);
}
