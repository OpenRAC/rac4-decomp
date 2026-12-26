/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct Hero Hero;
typedef struct {
    u8 pad0[0x3C];
    s32 (*set_action)(Hero *, s32, s32, s32, s32);
} HeroMethods;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *methods;
    u8 pad18[0x1C10 - 0x18];
    vu0_q move_target;
    u8 pad1C20[0x10];
    s32 f1C30;
    s32 is_move_started;
    s32 f1C38;
    s32 f1C3C;
    u8 pad1C40[0x25CC - 0x1C40];
    s32 hero_state;
};

/* Sets the point and radius an actor heads for and, unless it is already on the way, starts that state. */
void hero_start_move_to_point(Hero *self, vu0_q *point, f32 radius, s32 arg3, s32 arg4) {
    self->move_target = *point;
    self->move_target = vu0_set_w(self->move_target, vu0_w_float(radius));
    self->f1C30 = 0;
    self->is_move_started = 0;
    if ((u32)(self->hero_state - 100) >= 4) {
        self->methods->set_action(self, 0x66, 2, 0, 1);
        self->is_move_started = 1;
        self->f1C3C = arg3;
        self->f1C38 = arg4;
    }
}
