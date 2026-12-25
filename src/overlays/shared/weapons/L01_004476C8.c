/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x40];
    u8 active;
    u8 pad41[0x2F];
    vu0_q velocity;
    vu0_q wind;
} Type1;

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Type3;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[4];
    Type3 *f24;
    u8 pad28[0x48];
    f32 f70;
    u8 pad74[0x38];
    Type1 *fAC;
    u8 padB0[2];
    s16 fB2;
    u8 padB4[0x2C];
    vu0_q fE0;
} Type2;

extern s32 game_frame_count;
extern f32 rand_range(f32, f32);
extern void func_L01_00447370(Type2 *);

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Lets the wind push an object, most when it stands across it, and drops something every fifth frame. */
void func_L01_004476C8(Type2 *self) {
    Type1 *vars = self->fAC;
    f32 size = self->f70 / self->f24->f24;
    f32 force = rand_range(0.375f, 0.625f) * (1.0f - fabs_asm(dot(self->fE0, vars->wind)) + 0.1f);

    force *= size * size;
    if (vars->active && (self->fB2 + game_frame_count) % 5 == 0) {
        func_L01_00447370(self);
    }
    if (vars->active) {
        self->f10 = vu0_add_xyz(self->f10, vu0_scale_xyz(vars->velocity, vu0_float_x(force * 0.016666668f)));
    }
}
