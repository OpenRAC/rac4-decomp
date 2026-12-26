/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x40];
    u8 active;
    u8 pad41[0x2F];
    vu0_q velocity;
    vu0_q wind;
} BubbleVars;

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} MobyClass;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    MobyClass *moby_class;
    u8 pad28[0x48];
    f32 scale;
    u8 pad74[0x38];
    BubbleVars *vars;
    u8 padB0[2];
    s16 fB2;
    u8 padB4[0x2C];
    vu0_q up_axis;
} BubbleMoby;

extern s32 game_frame_count;
extern f32 rand_range_pal(f32, f32);
extern void bubble_sweep_and_collide(BubbleMoby *);

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Lets the wind push an object, most when it stands across it, and drops something every fifth frame. */
void bubble_drift(BubbleMoby *self) {
    BubbleVars *vars = self->vars;
    f32 size = self->scale / self->moby_class->scale;
    f32 force = rand_range_pal(0.375f, 0.625f) * (1.0f - fabs_asm(dot(self->up_axis, vars->wind)) + 0.1f);

    force *= size * size;
    if (vars->active && (self->fB2 + game_frame_count) % 5 == 0) {
        bubble_sweep_and_collide(self);
    }
    if (vars->active) {
        self->position = vu0_add_xyz(self->position, vu0_scale_xyz(vars->velocity, vu0_float_x(force * 0.020000001f)));
    }
}
