/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef int Quad __attribute__((mode(TI)));

typedef struct Observer {
    u8 pad0[0xC];
    f32 scale;
} Observer;

typedef struct Actor {
    u8 pad0[0x10];
    Quad position;
    u8 state;
    u8 pad21[0x9D];
    u8 flags;
    u8 padBF[0x31];
    u8 effect[0x10];
} Actor;

typedef struct State {
    u8 pad0[0x30];
    Observer *observer;
    u8 pad34[4];
    s16 range;
    s16 duration;
    s16 value;
    u8 kind;
} State;

extern u8 D_00221288;
extern u8 joint_transform_valid;
extern u8 D_00222460[];

extern s32 moby_is_dead_or_excluded(Observer *observer);
extern void moby_set_state(Actor *actor, s32 state, s32 animation);
extern s32 func_00451230(void *table, Observer *observer, Quad *position, State *state, u8 kind, s16 range, s32 mode);
extern void matrix_get_euler_angles(void *list, void *effect);
extern void moby_spawn_rising_sparks(Actor *actor, State *state, f32 progress, f32 scale);
extern s32 timer_tick_short(s16 *time);

static __inline__ s32 first_update(Actor *actor)
{
    if ((actor->flags ^ 1) & 1) {
        actor->flags |= 1;
        return 1;
    }
    return 0;
}

/* Runs a timed effect moby tied to an observer. It switches to the finished state when the
   observer is gone, the lookup fails or the timer runs out; a negative duration means no timer. */
void moby_timed_attachment_update(Actor *moby, State *state, s16 duration, s32 finished, s32 animate)
{
    f32 progress;
    f32 scale;

    if (moby_is_dead_or_excluded(state->observer) != 0) {
        state->observer = NULL;
        if (moby->state != finished) {
            moby_set_state(moby, finished, -1);
        }
        return;
    }
    if (duration < 0) {
        if (func_00451230(&D_00221288, state->observer, &moby->position, state, state->kind, state->range, 1) == 0) {
            moby_set_state(moby, finished, -1);
        }
        if (joint_transform_valid) {
            matrix_get_euler_angles(D_00222460, moby->effect);
        }
        return;
    }
    if (first_update(moby)) {
        if (state->duration <= 0) {
            state->duration = duration;
            state->value = 0;
        }
    }
    if (func_00451230(&D_00221288, state->observer, &moby->position, state, state->kind, state->range, 1) == 0) {
        moby_set_state(moby, finished, -1);
        return;
    }
    if (joint_transform_valid) {
        matrix_get_euler_angles(D_00222460, moby->effect);
    }
    progress = 1.0f - (f32)state->duration / (f32)duration;
    scale = state->observer->scale * (1.0f / 2048.0f);
    if (animate != 0) {
        moby_spawn_rising_sparks(moby, state, progress, scale);
    }
    if (timer_tick_short(&state->duration) != 0) {
        moby_set_state(moby, finished, -1);
    }
}
