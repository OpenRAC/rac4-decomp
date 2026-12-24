/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 pad0[6];
    u8 f18;
    u8 f19;
    s16 classId;
    s32 pad1C[5];
} Damage;

typedef struct {
    s32 from;
    s32 to;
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

extern Cuboid *D_00222DA0;
extern Target *D_003660F8[10];

extern void func_004742B0(Damage *, Moby *, s32, vu0_q, f32);
extern s32 func_L00_005A7230(vu0_q *, s32, Moby *, Damage *, f32);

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
void func_L01_004E5E50(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q start;
    f32 radius;
    s32 i;
    Target *target;

    if (vars->from != -1 && vars->to != -1) {
        start = D_00222DA0[vars->from].pos;
        radius = distance_xyz(start, D_00222DA0[vars->to].pos);
        for (i = 0, target = D_003660F8[0]; i < 10; i++, target = D_003660F8[i]) {
            if (target != 0 && (u8)outside(radius, start, target->center)) {
                Damage damage;
                vu0_q dir;
                vu0_q push;

                dir = vu0_sub_xyz(start, target->center);
                vu0_normalize(&dir);
                push = vu0_scale_xyz(dir, vu0_lit_x(3.0f));
                push = vu0_set_z(push, vu0_lit_x(1.0f));
                push = vu0_set_w(push, vu0_w_bits(0x45AFDF66));
                func_004742B0(&damage, moby, 1, push, 5.0f);
                damage.f18 = 0;
                damage.f19 = 1;
                damage.classId = moby->classId;
                func_L00_005A7230(&target->center, 0, moby, &damage, 1.5f);
            }
        }
    }
}
