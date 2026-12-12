#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x5F0];
    void *actor;
    u8 pad5F4[0x14];
    s16 f608;
} StationVars;

typedef struct {
    u8 pad00[0xAC];
    StationVars *vars;
} StationObject;

extern void func_0046D258(void *, s32, vu0_q *);
extern void *func_00495C00(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* Spawn an effect at the linked object with intensity set by the remaining duration. */
void func_L01_0045D738(StationObject *object)
{
    vu0_q position;
    vu0_q velocity;
    StationVars *state = object->vars;
    f32 amount = 1.0f - state->f608 / 100.0f;

    func_0046D258(state->actor, 3, &position);
    amount *= 210000.0f;
    qzero(&velocity);
    func_00495C00(&position, &velocity, 2, 0, 0x80204080, 0x80204080, amount, amount, 0.0f, 0);
}
