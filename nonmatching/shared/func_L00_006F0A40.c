/* Not matching yet: SIZE ours 504 / disc 516 (tools/try_func.py func_L00_006F0A40 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct { u8 flags; u8 pad1[3]; s32 uid; s32 time; s16 dir[3]; s16 pos[3]; } Msg;
typedef struct { u8 pad[0x10]; vu0_q pos; } Moby;
typedef struct {
    u8 pad0[0x210]; vu0_q v210; f32 dir[3]; u8 pad22C[0x240 - 0x22C]; f32 aim[3];
    u8 pad24C[0x290 - 0x24C]; vu0_q v290; vu0_q v2A0; Moby *moby; u8 pad2B4[0x2C0 - 0x2B4];
    s32 time; s32 aimTime; u8 pad2C8[0x2D8 - 0x2C8]; s32 flags; u8 pad2DC[0x2E1 - 0x2DC]; u8 b2E1;
    u8 pad2E2[0x2F4 - 0x2E2]; s32 blend;
} Vehicle;
extern Vehicle *func_L00_006F0C48(s32);

/* Applies a received vehicle state message: an aim-only message stores the aim, otherwise it stores the target position and angles and marks them new, to snap (flag 1) or blend over 30 frames (flag 2). */
void func_L00_006F0A40(Msg *msg) {
    Vehicle *v = func_L00_006F0C48(msg->uid);
    s32 flags;

    if (v == 0) {
        return;
    }
    if (msg->time < v->time) {
        return;
    }
    if (msg->flags & 4) {
        v->aim[0] = msg->dir[0] * 0.00019174759848f;
        v->aim[1] = msg->dir[1] * 0.00019174759848f;
        v->aim[2] = msg->dir[2] * 0.00019174759848f;
        v->aimTime = msg->time;
        return;
    }
    if (msg->flags & 8) {
        v->b2E1 = 1;
    } else {
        v->b2E1 = 0;
    }
    {
        u16 px[1];
        u16 py[1];
        u16 pz[1];
        f32 x, y, z;
        vu0_q pos;
        px[0] = msg->pos[0];
        py[0] = msg->pos[1];
        pz[0] = msg->pos[2];
        x = px[0] * 0.015625f;
        y = py[0] * 0.015625f;
        z = pz[0] * 0.015625f;
        flags = v->flags;
        pos = vu0_from_quad(pcpyld_asm(pextlw_asm(0x3F800000, vu0_bits(z)), pextlw_asm(vu0_bits(y), vu0_bits(x))));
        v->v210 = pos;
        v->dir[0] = msg->dir[0] * 0.00019174759848f;
        v->dir[1] = msg->dir[1] * 0.00019174759848f;
        v->dir[2] = msg->dir[2] * 0.00019174759848f;
        v->flags = flags | 1;
        v->time = msg->time;
        if (msg->flags & 1) {
            v->flags = flags | 0x11;
        } else if (msg->flags & 2) {
            v->blend = 30;
            v->v290 = v->moby->pos;
            v->v2A0 = vu0_sub_xyz(pos, v->moby->pos);
            v->flags = flags | 3;
        } else {
            v->flags = flags | 1;
        }
    }
}
