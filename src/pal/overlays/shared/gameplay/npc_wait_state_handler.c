/* cflags: @divpad -mvu0-use-vf0-vf2 -malign-loops=2 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x123];
    u8 blocked;
    u8 pad124[0x498 - 0x124];
    s32 mode;
    u8 pad49C[0x4A0 - 0x49C];
    s32 timer;
    u8 pad4A4[0x4A8 - 0x4A4];
    s32 cooldown;
    u8 pad4AC[0x4E0 - 0x4AC];
    vu0_q target;
} State;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    State *vars;
} Object;

extern s32 timer_tick_pal(s32 *timer);
extern void func_00474368(u8 *object, s32 state, s32 animation);

/* Distance in XY between the object and the saved target. */
static __inline__ f32 targetDistance(Object *object, State *vars)
{
    vu0_q scratch[2], delta, sum;

    do {
        delta = vu0_sub_xyz(object->position, vars->target);
        delta = vu0_square(delta);
        sum = vu0_sum_xy(delta);
    } while (0);
    scratch[1] = vu0_sqrt_x(&scratch[0], sum);
    return vu0_read_x(scratch[1]);
}

/* Enter state 3 when ready. Otherwise, on timeout or within three units in XY,
 * enter state 1 from state 2 and state 2 from any other. */
s32 npc_wait_state_handler(Object *object, s32 request)
{
    State *vars = object->vars;

    if (request) {
        if (vars->mode && !vars->cooldown && !vars->blocked) {
            func_00474368((u8 *)object, 3, -1);
            return 1;
        }
    } else if (!vars->mode) {
        if (timer_tick_pal(&vars->timer) || targetDistance(object, vars) < 3.0f) {
            func_00474368((u8 *)object, object->state == 2 ? 1 : 2, -1);
        }
        return 1;
    }
    return 0;
}
