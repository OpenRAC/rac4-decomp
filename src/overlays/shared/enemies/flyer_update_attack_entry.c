/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x123];
    u8 blocked;
    u8 pad124[0x4A0 - 0x124];
    s32 timer;
    u8 pad4A4[4];
    s32 cooldown;
    u8 pad4AC[0x4DC - 0x4AC];
    u8 mode;
    u8 pending;
    u8 pad4DE[0x500 - 0x4DE];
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
    vu0_q scratch[2], delta, sum;
    do {
        delta = vu0_sub_xyz(a, b);
        delta = vu0_square(delta);
        sum = vu0_sum_xy(delta);
    } while (0);
    scratch[1] = vu0_sqrt_x(&scratch[0], sum);
    return vu0_read_x(scratch[1]);
}

/* Enter state 3 when asked and ready, or leave when the timer ends or the target is within three units in XY. */
s32 flyer_update_attack_entry(Object *moby, s32 request)
{
    State *pvars = moby->state;

    if (request) {
        if (pvars->mode && !pvars->cooldown && !pvars->blocked) {
            pvars->pending = 0;
            moby_set_state((u8 *)moby, 3, -1);
            return 1;
        }
    } else if (!pvars->mode) {
        if (timer_tick(&pvars->timer) || distanceXY(pvars->target, moby->position) < 3.0f) {
            pvars->pending = 0;
            moby_set_state((u8 *)moby, moby->type != 2 ? 2 : 1, -1);
        }
        return 1;
    }
    return 0;
}
