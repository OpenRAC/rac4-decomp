/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x130]; vu0_q velocity;
    u8 pad140[0x1E60 - 0x140]; vu0_q push_velocity;
    u8 pad1E70[0x25D4 - 0x1E70]; s32 state_type;
    u8 pad25D8[0x2FCB - 0x25D8]; u8 pushed;
    u8 pad2FCC[0x3A90 - 0x2FCC]; vu0_q slow_push;
} Hero;

extern void hero_move_by_state(Hero *);

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

/* Returns the dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q sum[1];
    s32 acc;

    sum[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(sum[0]);
}

/* Adds the pending push to the hero's speed; when it stops him in his run, halves the speed he keeps. */
void hero_apply_slow_push(Hero *hero) {
    vu0_q push;

    hero_move_by_state(hero);
    push = hero->slow_push;
    hero->velocity = vu0_add_xyz(hero->velocity, push);
    hero->slow_push = vu0_zero_r();
    if (hero->state_type == 0xE && hero->pushed != 0) {
        f32 speed = length_of(hero->velocity);

        if (dot(hero->push_velocity, hero->velocity) < speed * speed * -0.6f) {
            hero->push_velocity = vu0_scale_xyz(hero->push_velocity, vu0_const_x(0x3F000000));
        }
    }
}
