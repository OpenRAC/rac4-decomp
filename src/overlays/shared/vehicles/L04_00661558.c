#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x14];
    u16 flags;
    u8 pad36[0x31];
    u8 state;
    u8 pad68[0x30];
    s32 timer;
} Body;

typedef struct {
    u8 pad00[0x270];
    vu0_q limit;
    u8 pad280[0x30];
    Body *body;
    u8 pad2B4[4];
    void *first;
    void *second;
    u8 pad2C0[0x10];
    s32 delay;
    u8 pad2D4[4];
    u32 mask;
} Rig;

extern u8 *func_00510C30(void *);
extern void func_0053D450(Rig *, void *, s32, s32);
extern void func_0053CF60(Rig *, void *, s32, s32);
extern void func_00519958(u8 *, s32);
extern f32 D_L04_002225FC;

/* When the body has fallen past the limit, detaches both riders and puts the body into its rest
 * state. */
void func_L04_00661558(Rig *rig, f32 margin) {
    s32 fallen = 0;
    u8 *rider;

    if (vu0_lane_z(rig->body->position) + margin < vu0_lane_z(rig->limit)) {
        fallen = 1;
    } else if (vu0_lane_z(rig->body->position) < D_L04_002225FC) {
        fallen = 1;
    }
    if ((u8)fallen) {
        rider = func_00510C30(rig->first);
        if (rider != 0) {
            rider[0x2662] = 2;
            func_0053D450(rig, rig->first, 0, 0);
            func_00519958(rider, 1);
            rider[0x2662] = 1;
        }
        rider = func_00510C30(rig->second);
        if (rider != 0) {
            rider[0x2662] = 2;
            func_0053CF60(rig, rig->second, 1, 0);
            func_00519958(rider, 1);
            rider[0x2662] = 1;
        }
        rig->body->timer = 0;
        rig->body->flags |= 0x41;
        rig->mask &= 0xFFFFFCFF;
        rig->body->state = 7;
        rig->delay = 0x1E;
    }
}
