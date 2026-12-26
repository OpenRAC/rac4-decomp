/* cflags: @divpad -mvu0-use-vf0-vf3 -malign-loops=2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
typedef struct {
    u8 pad000[0x1D4];
    f32 field1D4;
    u8 pad1D8[0x4B8 - 0x1D8];
    u8 alpha;
    u8 pad4B9[7];
    vu0_q previous;
} PositionVars;
typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[2];
    u8 field23;
    u8 pad24[0xE];
    s16 field32;
    u8 flags;
    u8 pad35;
    u16 field36;
    u8 pad38[0xAC - 0x38];
    PositionVars *vars;
    u8 padB0[0xC];
    s16 classNumber;
    u8 padBE[2];
    vu0_q row0;
    vu0_q row1;
} PositionObject;
extern s32 moby_motion_update(u8 *);
extern void moby_update_tint(u8 *, u8 *);
extern void recent_weapons_try_add_level(u8 *, s32, s32);
extern void moby_pack_render_fields(void *, u32, s32, s32, s32);
extern void int_move_toward(void *, s32, s32);
extern void moby_apply_neutral_light(u8 *);
extern s32 func_L01_005B4EB0(void *, s32);
extern s32 moby_set_far_drawing(void *, f32, f32, f32);

/* Skip states 12 and 13. Refresh the saved position only beyond 30 units. */
s32 npc_update_motion_and_fade(u8 *object)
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
    if (vars->alpha != 0) {
        s32 value = vars->alpha;
        int_move_toward(&value, 0xFF, 5);
        vars->alpha = *(u8 *)&value;
        if (vars->alpha < 0xFF) {
            {
                vu0_q a = self->row0;
                vu0_q b = self->row1;
                vu0_q k = vu0_float_x((f32)value / 255.0f);
                a = vu0_scale_xyz(a, k);
                b = vu0_scale_xyz(b, k);
                self->row0 = a;
                self->row1 = b;
            }
        }
        moby_pack_render_fields(object, 0xFF209010, 15, 15, 0);
        self->field23 = 0x46 - (value >> 3);
        self->field36 |= 8;
    }
    if (self->classNumber == 0x2758) {
        moby_apply_neutral_light(object);
    }
    return 1;
}
