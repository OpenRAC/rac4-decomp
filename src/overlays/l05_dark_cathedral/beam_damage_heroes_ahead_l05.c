/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    s32 pad0[6];
    u8 f18;
    u8 f19;
    s16 classId;
    s32 pad1C[5];
} Damage;

typedef struct {
    u8 pad0[0x20];
    vu0_q pos;
} Vars;

typedef struct {
    u8 pad0[0xA0];
    vu0_q center;
} Target;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[0xC];
    u16 classId;
} Moby;

extern Target *hero_list[10];

extern void damage_record_init(Damage *, Moby *, s32, vu0_q, f32);
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, Damage *, f32);

/* Returns the dot product of two vectors in the x lane. */
static __inline__ vu0_q dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return sum;
}

/* Hits every target in front of the plane through the point of the shot's line that is nearest to `to`. */
void beam_damage_heroes_ahead_l05(Moby *moby, vu0_q from, vu0_q to) {
    vu0_q dir;
    vu0_q hit;
    vu0_q pos;
    vu0_q along;
    Vars *vars = moby->vars;
    s32 i;
    vu0_q line;
    Target *target;

    dir = vu0_sub_xyz(from, vars->pos);
    vu0_normalize(&dir);
    line = dir;
    along = vu0_scale_xyz(line, dot(vu0_sub_xyz(to, vars->pos), line));
    pos = vars->pos;
    pos = vu0_add_xyz(pos, along);
    for (i = 0, target = hero_list[0]; i < 10; i++, target = hero_list[i]) {
        if (target != NULL && vec_x(dot(vu0_sub_xyz(target->center, pos), line)) > 0.0f) {
            Damage damage;
            vu0_q push = vu0_scale_xyz(line, vu0_lit_x(-3.0f));

            push = vu0_set_z(push, vu0_lit_x(1.0f));
            push = vu0_set_w(push, vu0_w_bits(0x45AFDF66));
            damage_record_init(&damage, moby, 1, push, 5.0f);
            damage.f18 = 0;
            damage.f19 = 1;
            damage.classId = moby->classId;
            hit = vu0_add_xyz(target->center, line);
            coll_test_sphere(&hit, 0, moby, &damage, 1.5f);
        }
    }
}
