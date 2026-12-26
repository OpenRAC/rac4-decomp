/* cflags: @divpad -mvu0-use-vf0-vf3 -malign-loops=2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad000[0x1D4];
    f32 field1D4;
    u8 pad1D8[0x4C0 - 0x1D8];
    vu0_q previous;
} PositionVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x11];
    s16 field32;
    u8 flags;
    u8 pad35[0xAC - 0x35];
    PositionVars *vars;
} PositionObject;

extern s32 moby_motion_update(u8 *);
extern void moby_update_tint(u8 *, u8 *);
extern void recent_weapons_try_add_level(u8 *, s32, s32);
extern s32 func_L01_005B4EB0(void *, s32);
extern s32 moby_set_far_drawing(void *, f32, f32, f32);

/* Skip states 12 and 13. Refresh the saved position only beyond 30 units. */
s32 creature_23ff_update_motion(u8 *object)
{
    PositionObject *self = (PositionObject *)object;
    PositionVars *vars = self->vars;
    vu0_q scratch[2], weight, delta, previous;

    if (self->state == 12 || self->state == 13) {
        return 0;
    }
    moby_motion_update(object);
    moby_update_tint(object, NULL);
    if ((self->flags ^ 1) & 1) {
        recent_weapons_try_add_level(object, 5, -1);
    }
    do {
        previous = vars->previous;
        delta = self->position;
        weight = vu0_ones();
        delta = vu0_sub_xyz(delta, previous);
        delta = vu0_square(delta);
        weight = vu0_sum_xyz(delta, weight);
    } while (0);
    scratch[1] = vu0_length_x(&scratch[0], weight, delta);
    if (vu0_read_x(scratch[1]) > 30.0f) {
        vars->previous = self->position;
    }
    func_L01_005B4EB0(object, 0);
    moby_set_far_drawing(object, self->field32, vars->field1D4, 0.0f);
    return 1;
}
