/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xD0];
    vu0_q fF0;
} Type1;

typedef struct {
    u8 pad0[0xC];
    u8 fC;
} Type2;

extern s32 D_00222B20;
extern void func_L01_00550790(void *, Type1 *, vu0_q *, vu0_q *, s32, s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);

/* Handles two messages: one adds the object to the scene again, the other two shake it loose at random. */
void func_L01_003FE3A8(Type1 *self, s32 kind, Type2 *message) {
    if (kind == 1) {
        if (message->fC) {
            func_L01_00550790(&D_00222B20, self, &self->f10, &self->fF0, 0, 0, 0);
        }
    } else if (kind >= 2) {
        if (kind < 4) {
            f32 step;

            self->f10 = vu0_add_z(self->f10, vu0_const_x(0x3F000000));
            step = rand_range(-1.5f, 1.5f);
            self->f10 = vu0_add_y(self->f10, vu0_float_x(step));
            step = rand_range(-1.5f, 1.5f);
            self->f10 = vu0_add_x(self->f10, vu0_float_x(step));
            ((f32 *)&self->fF0)[2] = rand_angle();
        }
    }
}
