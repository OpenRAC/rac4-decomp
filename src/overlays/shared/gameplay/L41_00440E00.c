#include "common.h"
#include "pal/l41_tower_slots.h"

typedef struct {
    u8 pad0[0x266D];
    u8 enabled;
    u8 pad266E[0x2F10 - 0x266E];
    s32 value;
    s32 selector;
} TowerAccumulatorInput;

typedef struct {
    u8 pad0[4];
    s32 slot;
    u8 pad8[0x28 - 8];
    f32 accumulator;
    u8 pad2C[4];
    s32 value;
} TowerAccumulatorState;

typedef struct {
    u8 pad0[0xAC];
    TowerAccumulatorState *state;
} TowerAccumulatorObject;

extern f32 func_L41_00440C50(s32);

/* Apply the enabled input's selector to the object's accumulator. */
void func_L41_00440E00(TowerAccumulatorInput *input, TowerAccumulatorObject *object)
{
    TowerAccumulatorState *state = object->state;
    s32 selector = input->selector;

    if (input->enabled) {
        f32 result;
        f32 factor;
        s32 slot;
        s32 value = input->value;

        state->value = value;
        result = func_L41_00440C50(selector);
        slot = state->slot;
        if (slot != 10 && D_0036D600.group2[slot] == 3) {
            factor = 0.5f;
        } else {
            factor = 1.0f;
        }
        state->accumulator += (result * 0.01f) * factor;
    }
}
