#include "common.h"

typedef int Quad __attribute__((mode(TI)));

typedef struct Target {
    u8 pad0[0x10];
    Quad position;
    u8 pad1[0x9E];
    u8 flags;
} Target;

typedef struct State {
    u8 pad0[0x30];
    void *observer;
    u8 pad1[6];
    s16 duration;
    s16 value;
} State;

extern s32 func_00472818(void *observer);
extern void func_00473A88(Target *target, s32 state, s32 animation);
extern void func_00421B00(Target *target, State *state);
extern void func_00421800(Target *target, f32 low, f32 high);
extern s32 func_00421670(Quad position, State *state);
extern void func_004E2118(s32 arg0, s32 arg1, Target *target, s32 arg3, s32 kind);
extern s32 func_00453508(s16 *time);

static __inline__ s32 first_update(Target *target)
{
    if ((target->flags ^ 1) & 1) {
        target->flags |= 1;
        return 1;
    }
    return 0;
}

void func_00421CC8(Target *target, State *state, s16 duration, s32 unused, s32 started, s32 finished, s32 scale)
{
    if (func_00472818(state->observer) != 0) {
        state->observer = NULL;
        func_00473A88(target, finished, -1);
        return;
    }
    if (first_update(target)) {
        state->duration = duration;
        state->value = 0;
    }
    func_00421B00(target, state);
    if (scale != 0) {
        func_00421800(target, 0.0f, 1.0f);
    }
    if (func_00421670(target->position, state) != 0) {
        func_00473A88(target, started, -1);
        func_004E2118(0, 0, target, 0, 0x24F0);
    }
    if (func_00453508(&state->duration) != 0) {
        func_00473A88(target, finished, -1);
    }
}
