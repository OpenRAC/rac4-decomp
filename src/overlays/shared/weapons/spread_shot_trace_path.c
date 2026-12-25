/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    u8 pad0000[0x26E4];
    u8 *f26E4;
} Hero;

typedef struct {
    u8 pad000[0xF0];
    Hero *fF0;
    u8 padF4[0xC];
    vu0_q f100[10][15];
    u8 padA60[0x38];
    s32 fA98;
} Vars;

typedef struct {
    u8 pad000[0x100];
    vu0_q f100;
} PathPoint;

struct Moby {
    u8 pad00[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Vars *fAC;
};

typedef struct {
    vu0_q velocity;
    u8 pad10[0x20];
} Damage;

typedef struct {
    u8 pad00[0x18];
    Moby *f18;
    u8 pad1C[4];
    vu0_q f20;
    u8 pad30[0x10];
    vu0_q f40;
} Hit;

typedef void (*Hook)(s32);

extern Hit trace_result;
extern s32 D_00222B50[2];
extern f32 damage_bonus_per_mod;

extern Hook *class_vtable_get(s32, s32, s32);
extern s32 alpha_mod_installed_count(u8 *, s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern void func_L01_00478590(Moby *, Damage *);
extern void moby_damage_queue(Moby *, Damage *);
extern void shot_impact_effect_spawn(vu0_q, vu0_q);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* A vector scaled to length 1, by address. */
static __inline__ vu0_q unit_at(const vu0_q *v) {
    return unit_of(*v);
}

/* A vector, by address. */
static __inline__ vu0_q value_at(const vu0_q *v) {
    return *v;
}

/* Point i of a path: the points start at 0x100, 15 to a path. */
static __inline__ PathPoint *path_point(Vars *vars, s32 index, s32 i) {
    return (PathPoint *)((u8 *)vars + index * 0xF0 + i * 0x10);
}

/* Follows one of a bolt's paths; where it hits something, ends the path there, hurts what was hit and shows the impact. */
void spread_shot_trace_path(Moby *moby, s32 index) {
    Vars *vars = moby->fAC;
    Hook *hook = class_vtable_get(0x260A, 0, 4);
    s32 damage_mods, i;
    Vector from;
    vu0_q to;

    if (hook != 0) {
        (*hook)(0);
    }
    damage_mods = alpha_mod_installed_count(vars->fF0->f26E4, 3, 4);
    from.q = path_point(vars, index, 0)->f100;
    for (i = 1; i < vars->fA98; i++) {
        to = path_point(vars, index, i)->f100;
        if (coll_test_line(&from.q, &to, 4, 0, 0)) {
            path_point(vars, index, i)->f100 = value_at(&trace_result.f20);
            if (i < vars->fA98 - 1) {
                path_point(vars, index, i + 1)->f100 = *(vu0_q *)D_00222B50;
            }
            if (trace_result.f18 != 0) {
                Damage damage;

                func_L01_00478590(moby, &damage);
                damage.velocity = vu0_resize_copy(vu0_sub_xyz(trace_result.f18->f10, moby->f10), (damage_mods * damage_bonus_per_mod + 1.0f) * 0.5f);
                moby_damage_queue(trace_result.f18, &damage);
            }
            {
                vu0_q normal = unit_at(&trace_result.f40);
                const vu0_q *point = &trace_result.f20;

                shot_impact_effect_spawn(*point, normal);
            }
            break;
        }
        from.q = to;
    }
    if (hook != 0) {
        (*hook)(1);
    }
}
