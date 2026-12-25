/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0x123];
    u8 blocked;
    u8 pad124[0x498 - 0x124];
    s32 mode;
    u8 pad49C[4];
    s32 timer;
    u8 pad4A4[4];
    s32 cooldown;
    u8 pad4AC[0x4E0 - 0x4AC];
    vu0_q target;
} State;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 type;
    u8 pad21[0xAC - 0x21];
    State *state;
} Object;

extern s32 timer_tick(s32 *timer);
extern void moby_set_state(u8 *object, s32 state, s32 animation);

static __inline__ f32 distanceXY(vu0_q b, vu0_q a) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* Enter state 3 when asked and ready, or leave when the timer ends or the target is within three units in XY. */
s32 func_L01_00491CB8(Object *object, s32 request)
{
    State *state = object->state;

    if (request) {
        if (state->mode && !state->cooldown && !state->blocked) {
            moby_set_state((u8 *)object, 3, -1);
            return 1;
        }
    } else if (!state->mode) {
        if (timer_tick(&state->timer) || distanceXY(state->target, object->position) < 3.0f) {
            moby_set_state((u8 *)object, object->type != 2 ? 2 : 1, -1);
        }
        return 1;
    }
    return 0;
}
