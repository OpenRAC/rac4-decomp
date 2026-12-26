/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad000[0x218];
    s32 selectedEffect;
    s32 lastEffect;
    u8 pad220[0x10];
    s32 lastFirstEffect;
    s32 previousFirstEffect;
    s32 lastSecondEffect;
    s32 previousSecondEffect;
} EffectState;

typedef struct {
    u8 pad00[0xAC];
    EffectState *state;
} EffectObject;

s32 control_boss_defeat_count_l15 = 0;
extern s32 game_frame_count;
extern s16 message_queue_count[];
extern s32 rand_pick_no_repeat(s32 *previousEffect, s32 count, ...);
extern s32 message_request_pal(s16 effect, s16 a, s16 b, s32 c, f32 x, f32 y, f32 z, f32 w);

static inline void enqueue_effect(EffectState *state)
{
    message_request_pal((s16)state->selectedEffect, -1, 2, 0, 0.75f, 1.0f, 0.0f, 64.0f);
}

static inline void publish_effect(EffectState *state, s32 *lastInGroup)
{
    *lastInGroup = game_frame_count;
    *(s32 *)((u8 *)state + 0x21C) = game_frame_count;
    enqueue_effect(state);
}

void control_boss_say_new_attack(EffectObject *object)
{
    EffectState *state = object->state;
    s32 selected;

    if ((s32)((u32)game_frame_count - 1500U) < state->lastFirstEffect)
        return;
    if ((s32)((u32)game_frame_count - 750U) < state->lastEffect)
        return;
    if (message_queue_count[0] != 0)
        return;

    selected = rand_pick_no_repeat(&state->previousFirstEffect, 4, 0x2B15, 0x2B3D, 0x2B31, 0x2B33);
    state->selectedEffect = selected;
    if (selected >= 0)
        publish_effect(state, (s32 *)((u8 *)state + 0x230));
}

/* Has the boss say a fixed line: 0x2B28 when the second argument is set, else 0x2B39 or 0x2B3A
   by the low bit of `control_boss_defeat_count_l15`. */
void control_boss_say_form_two(EffectObject *object, s32 second_line)
{
    EffectState *state = object->state;
    if (!second_line) {
        if (control_boss_defeat_count_l15 & 1)
            state->selectedEffect = 0x2B3A;
        else
            state->selectedEffect = 0x2B39;
    } else {
        state->selectedEffect = 0x2B28;
    }

    if (*(s32 *)((u8 *)state + 0x218) >= 0) {
        state->lastEffect = game_frame_count;
        enqueue_effect(state);
    }
}

void control_boss_say_state_ten(EffectObject *object)
{
    EffectState *state = object->state;
    s32 selected;

    if ((s32)((u32)game_frame_count - 1500U) < state->lastSecondEffect)
        return;
    if ((s32)((u32)game_frame_count - 750U) < state->lastEffect)
        return;
    if (message_queue_count[0] != 0)
        return;

    selected = rand_pick_no_repeat(&state->previousSecondEffect, 3, 0x2B17, 0x2B18, 0x2B19);
    state->selectedEffect = selected;
    if (selected >= 0)
        publish_effect(state, (s32 *)((u8 *)state + 0x238));
}
