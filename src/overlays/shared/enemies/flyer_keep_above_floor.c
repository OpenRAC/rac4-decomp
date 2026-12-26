/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
typedef struct {
    u8 pad000[0x123];
    u8 kind;
    u8 pad124[0x1D4 - 0x124];
    f32 field1D4;
    u8 pad1D8[0x4E0 - 0x1D8];
    vu0_q previous;
} PositionVars;
typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x11];
    s16 field32;
    u8 flags;
    u8 pad35[0x48 - 0x35];
    f32 field48;
    u8 pad4C[0x6A - 0x4C];
    u16 count;
    u8 pad6C[0xAC - 0x6C];
    PositionVars *vars;
} PositionObject;
extern s32 moby_motion_update(u8 *);
extern void moby_update_tint(u8 *, u8 *);
extern void recent_weapons_try_add_level(u8 *, s32, s32);
extern s32 func_L01_005B4EB0(void *, s32);
extern s32 moby_set_far_drawing(void *, f32, f32, f32);

static __inline__ s32 below(f32 a, f32 b) {
    s32 r = 1;
    if (!(a < b))
        r = 0;
    return (u8)r;
}
/* Ticks the object's counter, keeps its saved position and lifts it above the floor. */
s32 flyer_keep_above_floor(u8 *moby)
{
    PositionObject *self = (PositionObject *)moby;
    PositionVars *vars = self->vars;
    vu0_q scratch[2], weight, delta, previous;
    f32 floor;

    if (self->state == 14 || self->state == 15 || self->state == 7 || self->state == 8) {
        return 0;
    }
    self->count++;
    moby_motion_update(moby);
    if (vars->kind == 3) {
        self->field48 = 2.0f;
    }
    moby_update_tint(moby, NULL);
    if ((self->flags ^ 1) & 1) {
        recent_weapons_try_add_level(moby, 5, -1);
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
    if (30.0f < vu0_read_x(scratch[1])) {
        vars->previous = self->position;
    }
    func_L01_005B4EB0(moby, 0);
    moby_set_far_drawing(moby, self->field32, vars->field1D4, 0.0f);
    floor = vars->field1D4 + 1.0f;
    if (below(vec_z(self->position), floor)) {
        self->position = vu0_set_z(self->position, vu0_float_x(floor));
    }
    return 1;
}
