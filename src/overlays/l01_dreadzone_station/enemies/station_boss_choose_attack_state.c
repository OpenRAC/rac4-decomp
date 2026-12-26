/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Target;

typedef struct {
    u8 pad000[0x320];
    Target *target;
    u8 pad324[0x2F8];
    s32 fired;
    u8 pad620[0xA8];
    s32 turret_count;
    u8 pad6CC[0x80];
    s32 requested_state;
    s32 attack_retry_count;
} StationBossVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    StationBossVars *state;
} Object;

extern vu0_q station_boss_arena_center;
extern void station_boss_enter_state(Object *, s32, s32, s32);
extern void station_boss_set_move_target(Object *, s32);
extern s32 station_boss_line_of_fire_clear(Object *);
extern s32 station_boss_pick_position_near_target(Object *);

/* Picks the next state from the distance to the target: 3 when it is far, 0x11 or 0x10 when close (by the distance to a fixed point), otherwise by the retry counters. Returns 1 and remembers the request when the state changed. */
s32 station_boss_choose_attack_state(Object *object, s32 request, s32 force) {
    StationBossVars *state = object->state;
    s32 changed = 0;
    vu0_q scratch[3];
    vu0_q delta, sum, position, other;

    if (!force && state->target != 0) {
        delta = vu0_sub_xyz(object->position, state->target->position);
        sum = vu0_sum_xy(vu0_mul(delta, delta));
        scratch[0] = sum;
        if (529.0f < vu0_read_x(sum)) {
            station_boss_enter_state(object, 3, -1, 0);
            changed = 1;
            goto done;
        }
    }
    if (state->target != 0) {
        position = object->position;
        other = state->target->position;
        delta = vu0_sub_xyz(position, other);
        sum = vu0_sum_xy(vu0_mul(delta, delta));
        scratch[0] = sum;
        if (vu0_read_x(sum) < 100.0f) {
            other = station_boss_arena_center;
            position = vu0_sub_xyz(position, other);
            sum = vu0_mul(position, position);
            sum = vu0_sum_xy(sum);
            sum = vu0_sqrt(sum, &scratch[1]);
            if (21.5f < vu0_read_x(sum)) {
                station_boss_set_move_target(object, 0);
                station_boss_enter_state(object, 0x11, -1, 0);
            } else {
                station_boss_enter_state(object, 0x10, -1, 0);
            }
            changed = 1;
            goto done;
        }
    }
    if (state->attack_retry_count >= 3) {
        state->attack_retry_count = 0;
        if (station_boss_pick_position_near_target(object)) {
            state->fired = 1;
            station_boss_enter_state(object, 0x11, -1, 0);
            changed = 1;
        }
    } else if (state->turret_count > 0 && !station_boss_line_of_fire_clear(object) && station_boss_pick_position_near_target(object)) {
        station_boss_enter_state(object, 0x11, -1, 0);
        changed = 1;
    }
done:
    if (changed) {
        state->requested_state = request;
        return 1;
    }
    return 0;
}
