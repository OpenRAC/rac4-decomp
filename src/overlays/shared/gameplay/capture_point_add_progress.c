#include "common.h"
#include "pal/l41_tower_slots.h"
#include "names/level_41.h"
#include "names/levels.h"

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

extern f32 capture_point_get_team_sign(s32);

/* Apply the enabled input's selector to the object's accumulator. */
void capture_point_add_progress(TowerAccumulatorInput *input, TowerAccumulatorObject *object)
{
    TowerAccumulatorState *state = object->state;
    s32 selector = input->selector;

    if (input->enabled) {
        f32 result;
        f32 factor;
        s32 slot;
        s32 value = input->value;

        state->value = value;
        result = capture_point_get_team_sign(selector);
        slot = state->slot;
        if (slot != 10 && match_player_stats.group2[slot] == 3) {
            factor = 0.5f;
        } else {
            factor = 1.0f;
        }
        state->accumulator += (result * 0.01f) * factor;
    }
}
