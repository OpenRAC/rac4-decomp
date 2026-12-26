/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xD0];
    vu0_q rotation;
} LooseObjectMoby;

typedef struct {
    u8 pad0[0xC];
    u8 fC;
} LooseObjectMessage;

extern s32 D_00222B20;
extern void spawn_effect_class_dispatch(void *, LooseObjectMoby *, vu0_q *, vu0_q *, s32, s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);

/* Handles two messages: one adds the object to the scene again, the other two shake it loose at random. */
void func_L01_003FE3A8(LooseObjectMoby *self, s32 kind, LooseObjectMessage *message) {
    if (kind == 1) {
        if (message->fC) {
            spawn_effect_class_dispatch(&D_00222B20, self, &self->position, &self->rotation, 0, 0, 0);
        }
    } else if (kind >= 2) {
        if (kind < 4) {
            f32 step;

            self->position = vu0_add_z(self->position, vu0_const_x(0x3F000000));
            step = rand_range(-1.5f, 1.5f);
            self->position = vu0_add_y(self->position, vu0_float_x(step));
            step = rand_range(-1.5f, 1.5f);
            self->position = vu0_add_x(self->position, vu0_float_x(step));
            ((f32 *)&self->rotation)[2] = rand_angle();
        }
    }
}
