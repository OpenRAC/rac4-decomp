/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0x123];
    u8 blocked;
    u8 pad124[0x4A2 - 0x124];
    s16 timer;
    s16 cooldown;
    u8 pad4A6[0x4BC - 0x4A6];
    u8 mode;
    u8 pad4BD[0x500 - 0x4BD];
    vu0_q target;
} State;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    State *state;
} Object;

extern s32 timer_tick_short(s16 *timer);
extern void moby_set_state(u8 *object, s32 state, s32 animation);

/* Enter state 3 when ready, or state 2 on timeout or within three units in XY. */
s32 func_L01_004C1260(Object *object, s32 request)
{
    State *state = object->state;
    vu0_q scratch[2], delta, sum;

    if (request) {
        if (state->mode && !state->cooldown && !state->blocked) {
            moby_set_state((u8 *)object, 3, -1);
            return 1;
        }
    } else if (!state->mode) {
        if (timer_tick_short(&state->timer)) {
            moby_set_state((u8 *)object, 2, -1);
            return 1;
        }
        do {
            delta = vu0_sub_xyz(object->position, state->target);
            delta = vu0_square(delta);
            sum = vu0_sum_xy(delta);
        } while (0);
        scratch[1] = vu0_sqrt_x(&scratch[0], sum);
        if (vu0_read_x(scratch[1]) < 3.0f) {
            moby_set_state((u8 *)object, 2, -1);
            return 1;
        }
    }
    return 0;
}
