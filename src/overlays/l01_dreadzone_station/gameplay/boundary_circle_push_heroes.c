/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    s32 pad0[6];
    u8 reaction;
    u8 f19;
    s16 classId;
    s32 pad1C[5];
} Damage;

typedef struct {
    s32 center_cuboid;
    s32 edge_cuboid;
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

typedef struct {
    u8 pad0[0x30];
    vu0_q pos;
    u8 pad40[0x40];
} Cuboid;

extern Cuboid *level_cuboids;
extern Target *hero_pointers[10];

extern void damage_record_init(Damage *, Moby *, s32, vu0_q, f32);
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, Damage *, f32);

static __inline__ f32 distance_xyz(vu0_q b, vu0_q a) {
    vu0_q saved[2];
    vu0_q ones = vu0_ones();
    vu0_q d = vu0_sub_xyz(a, b);
    d = vu0_mul(d, d);
    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(d, ones), saved));
}

static __inline__ f32 distance_xy(vu0_q b, vu0_q a) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(a, b);
    d = vu0_mul(d, d);
    d = vu0_sum_xy(d);
    return vu0_read_x(vu0_sqrt_into(d, saved, d));
}

static __inline__ s32 outside(f32 radius, vu0_q centre, vu0_q point) {
    return radius <= distance_xy(centre, point);
}

/* Hits every player outside the circle that runs through two cuboids, pushing back towards its centre. */
void boundary_circle_push_heroes(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q center;
    f32 radius;
    s32 i;
    Target *target;

    if (vars->center_cuboid != -1 && vars->edge_cuboid != -1) {
        center = level_cuboids[vars->center_cuboid].pos;
        radius = distance_xyz(center, level_cuboids[vars->edge_cuboid].pos);
        for (i = 0, target = hero_pointers[0]; i < 10; i++, target = hero_pointers[i]) {
            if (target != 0 && (u8)outside(radius, center, target->center)) {
                Damage damage;
                vu0_q dir;
                vu0_q push;

                dir = vu0_sub_xyz(center, target->center);
                vu0_normalize(&dir);
                push = vu0_scale_xyz(dir, vu0_lit_x(3.0f));
                push = vu0_set_z(push, vu0_lit_x(1.0f));
                push = vu0_set_w(push, vu0_w_bits(0x45AFDF66));
                damage_record_init(&damage, moby, 1, push, 5.0f);
                damage.reaction = 0;
                damage.f19 = 1;
                damage.classId = moby->classId;
                coll_test_sphere(&target->center, 0, moby, &damage, 1.5f);
            }
        }
    }
}
