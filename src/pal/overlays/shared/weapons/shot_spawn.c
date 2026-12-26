/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q velocity;
    vu0_q impact;
    s32 player;
    s32 f24;
    s32 flags;
    f32 damage;
    f32 length;
    f32 full_length;
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    s16 life;
    u8 landed;
    u8 kind;
    s32 f4C;
    s32 f50;
    s32 color_index;
    s32 interval;
    f32 speed;
} ShotVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 alpha;
    u8 f31;
    u16 f32_;
    u16 flags;
    u8 pad36[0xAC - 0x36];
    ShotVars *vars;
    u8 padB0[8];
    s32 owner;
} ShotMoby;

extern ShotMoby *moby_spawn_pal(s32, s32);

static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];
    vu0_q product = vu0_square(v);
    vu0_q sum = vu0_sum_xyz(product, vu0_ones());

    product = vu0_sqrt_into(sum, saved, product);
    return product;
}

/* Spawns a shot moby of class 0x1B35 with a position, velocity, owner and damage. The number of
   frames between collision tests comes from the test length divided by the speed, kept from 1 to
   3. Returns the moby, or 0. */
ShotMoby *shot_spawn(vu0_q *position, vu0_q *velocity, s32 owner, s32 a3, s32 a4, s32 player, s32 a6, f32 test_length, f32 damage) {
    ShotMoby *shot = moby_spawn_pal(0x1B35, 0xC0);
    ShotVars *vars;
    f32 speed;
    s32 interval, clamped_interval;

    if (shot != 0) {
        shot->alpha = 0xFF;
        shot->f32_ = 0xFF;
        shot->f31 = 1;
        shot->owner = owner;
        shot->flags |= 0x41;
        shot->state = 0;
        vars = shot->vars;
        shot->position = *position;
        vars->player = player;
        vars->f24 = a6;
        vars->color_index = -1;
        vars->life = 17;
        vars->full_length = test_length;
        vu0_store_x(&vars->length, length(*velocity));
        vars->velocity = *velocity;
        speed = vu0_read_x(length(*velocity));
        interval = (s32)(test_length / speed);
        vars->flags = 0x801;
        vars->impact = 0;
        vars->speed = speed;
        vars->damage = damage;
        vars->f40 = a3;
        vars->f4C = a4;
        vars->landed = 0;
        vars->kind = 0;
        vars->f3C = 0;
        clamped_interval = interval < 4 ? interval : 3;
        vars->interval = clamped_interval > 0 ? clamped_interval : 1;
    }
    return shot;
}
