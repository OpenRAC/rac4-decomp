/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad0[0x130]; vu0_q f130;
    u8 pad140[0x1E60 - 0x140]; vu0_q f1E60;
    u8 pad1E70[0x25D4 - 0x1E70]; s32 f25D4;
    u8 pad25D8[0x2FCB - 0x25D8]; u8 f2FCB;
    u8 pad2FCC[0x3A90 - 0x2FCC]; vu0_q f3A90;
} Hero;

extern void func_005274A0(Hero *);

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q sum[1];
    s32 acc;

    sum[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(sum[0]);
}

/* Adds the pending push to the hero's speed; when it stops him in his run, halves the speed he keeps. */
void func_L00_006ECF40(Hero *hero) {
    vu0_q push;

    func_005274A0(hero);
    push = hero->f3A90;
    hero->f130 = vu0_add_xyz(hero->f130, push);
    hero->f3A90 = vu0_zero_r();
    if (hero->f25D4 == 0xE && hero->f2FCB != 0) {
        f32 speed = length_of(hero->f130);

        if (dot(hero->f1E60, hero->f130) < speed * speed * -0.6f) {
            hero->f1E60 = vu0_scale_xyz(hero->f1E60, vu0_const_x(0x3F000000));
        }
    }
}
