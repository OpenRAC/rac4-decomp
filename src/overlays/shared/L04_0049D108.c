/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x370];
    vu0_q f370;
    u8 pad380[0x720 - 0x380];
    f32 f720;
    u8 f724;
} Vars;
typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q fC0[4];
} Moby;

s32 D_00221A50[2] = {4, 5};
s32 D_00221A58[2] = {6, 7};
extern vu0_q D_003A4760[];
vu0_q *D_00221ABC = D_003A4760;
extern void func_0046C978(Moby *, s32, vu0_q *);
extern f32 func_004725D8(f32, f32);
extern void func_00493040(vu0_q *, f32, u8 *, s32, f32);

static __inline__ f32 length2(vu0_q v) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

static __inline__ s32 joint(const s32 *joints, s32 leg) {
    return joints[leg % 2];
}

/* Throws up dust under each foot that is on the ground, more often the faster the object moves. */
void func_L04_0049D108(Moby *moby) {
    Vars *vars = moby->vars;
    f32 chance;
    s32 i;

    if (!vars->f724) {
        return;
    }
    chance = 0.1f + length2(vars->f370) * 1.5f;
    if (chance <= func_004725D8(0.0f, 1.0f)) {
        return;
    }
    for (i = 0; i < 4; i++) {
        const vu0_q *turn = moby->fC0;
        if ((vars->f724 >> i) & 1) {
            vu0_q point;
            f32 size;
            if (i < 2) {
                func_0046C978(moby, joint(D_00221A50, i), &point);
                size = func_004725D8(0.6f, 1.0f);
            } else {
                func_0046C978(moby, D_00221A58[i % 2], &point);
                point = vu0_turn_point(D_00221ABC[i % 2], turn, point);
                size = func_004725D8(1.0f, 1.4f);
            }
            point = vu0_set_z(point, vu0_load_x(vars->f720));
            func_00493040(&point, size, 0, -1, 5250.0f);
        }
    }
}
