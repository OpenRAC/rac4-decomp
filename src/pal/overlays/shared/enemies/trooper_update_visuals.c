/* cflags: @divpad -mvu0-use-vf0-vf3 -malign-loops=2 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad000[0x1D4];
    f32 field1D4;
    u8 pad1D8[0x4BF - 0x1D8];
    u8 field4BF;
    u8 pad4C0[0x4C8 - 0x4C0];
    void *field4C8;
    u8 pad4CC[0x4DC - 0x4CC];
    u8 alpha;
    u8 pad4DD[0x4E0 - 0x4DD];
    vu0_q previous;
} ObjectVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x23 - 0x21];
    u8 field23;
    u8 pad24[0x32 - 0x24];
    s16 field32;
    u8 flags;
    u8 pad35;
    u16 field36;
    u8 pad38[0x48 - 0x38];
    f32 field48;
    u8 pad4C[0x6A - 0x4C];
    u16 field6A;
    u8 pad6C[0xAC - 0x6C];
    ObjectVars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 fieldBC;
    u8 padBE[0xC0 - 0xBE];
    vu0_q axisX;
    vu0_q axisY;
} Object;

extern s32 moby_motion_update(u8 *);
extern void moby_update_tint(u8 *, u8 *);
extern void func_L01_005AC970(u8 *, s32, s32);
extern s32 func_L01_005B93B8(void *, s32);
extern s32 moby_set_far_drawing(void *, f32, f32, f32);
extern f32 int_move_toward(s32 *current, s32 target, s32 step);
extern void moby_pack_render_fields_pal(void *object, u32 color, u64 first, u64 second, u64 third);
extern void moby_apply_neutral_light(u8 *);
extern void moby_attach_to_joint(void *, void *, s32, s32);

/* Updates motion, attached weapon and saved position each frame, and fades and tints the moby
   while the pvar byte at 0x4DC counts up. Returns 0 in states 14, 16 and 17. */
s32 trooper_update_visuals(u8 *object)
{
    Object *self = (Object *)object;
    ObjectVars *vars = self->vars;
    vu0_q scratch[2], weight, delta, previous;

    if (self->state == 16) {
        return 0;
    }
    moby_motion_update(object);
    if (self->state == 14 || self->state == 17) {
        return 0;
    }
    moby_update_tint(object, NULL);
    if (vars->field4BF) {
        if (vars->field4C8) {
            moby_attach_to_joint(object, vars->field4C8, 3, 0);
        }
    }
    if ((self->flags ^ 1) & 1) {
        func_L01_005AC970(object, 5, -1);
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
    func_L01_005B93B8(object, 0);
    moby_set_far_drawing(object, self->field32, vars->field1D4, 0.0f);
    if (vars->alpha) {
        s32 value = vars->alpha;

        int_move_toward(&value, 255, 4);
        vars->alpha = value;
        if (vars->alpha < 255) {
            vu0_q x = self->axisX;
            vu0_q y = self->axisY;
            vu0_q scale = vu0_float_x((f32)value / 255.0f);

            self->axisX = vu0_scale_xyz(x, scale);
            self->axisY = vu0_scale_xyz(y, scale);
        }
        moby_pack_render_fields_pal(object, 0xFF209010, 15, 15, 0);
        self->field23 = 70 - (value >> 3);
        self->field36 |= 8;
    }
    if (self->fieldBC == 0x2463) {
        moby_apply_neutral_light(object);
    }
    return 1;
}
