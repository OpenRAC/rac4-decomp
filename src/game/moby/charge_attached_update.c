#include "common.h"
#include "names/game.h"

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

extern s32 moby_is_dead_or_excluded(void *observer);
extern void moby_set_state(Target *target, s32 state, s32 animation);
extern void moby_move_toward_link_spot(Target *target, State *state);
extern void sparks_spray_from_target(Target *target, f32 low, f32 high);
extern s32 moby_shapes_find_point_by_value(Quad position, State *state);
extern void sound_play_class_at(s32 arg0, s32 arg1, Target *target, s32 arg3, s32 kind);
extern s32 timer_tick_short(s16 *time);

static __inline__ s32 first_update(Target *target)
{
    if ((target->flags ^ 1) & 1) {
        target->flags |= 1;
        return 1;
    }
    return 0;
}

/* Runs a moby that follows an observer: restarts its timer on the first update, moves to the
   started state when a shape contains its position, and to the finished state when the timer or
   the observer ends. */
void charge_attached_update(Target *moby, State *state, s16 duration, s32 unused, s32 started, s32 finished, s32 scale)
{
    if (moby_is_dead_or_excluded(state->observer) != 0) {
        state->observer = NULL;
        moby_set_state(moby, finished, -1);
        return;
    }
    if (first_update(moby)) {
        state->duration = duration;
        state->value = 0;
    }
    moby_move_toward_link_spot(moby, state);
    if (scale != 0) {
        sparks_spray_from_target(moby, 0.0f, 1.0f);
    }
    if (moby_shapes_find_point_by_value(moby->position, state) != 0) {
        moby_set_state(moby, started, -1);
        sound_play_class_at(0, 0, moby, 0, 0x24F0);
    }
    if (timer_tick_short(&state->duration) != 0) {
        moby_set_state(moby, finished, -1);
    }
}
