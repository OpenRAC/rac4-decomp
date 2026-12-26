/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x4C];
    s32 (*get_view_index)(Hero *);
} HeroMethods;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *methods;
    u8 pad18[0xA0 - 0x18];
    vu0_q position;
    u8 padB0[0x266D - 0xB0];
    u8 is_local;
    u8 pad266E[0x31F0 - 0x266E];
};

typedef struct {
    vu0_q normal;
    vu0_q f10;
    u8 has_effects;
    u8 f21;
    u8 life_frames;
    u8 pad23[5];
    s32 damage_frames;
    f32 f2C;
    s32 f30;
    f32 damage;
    u8 pad38[0x18];
    vu0_q f50;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *pvars;
    u8 padB0[0x10];
    vu0_q basis[3];
};

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    u8 pad30[0x470 - 0x30];
} Slot;

extern s32 *hero_count_ptr;
extern Hero hero_list_full_pal[];
extern Slot cameras[];
extern s32 D_L01_00222B98;
extern s32 D_00223220;
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern void quat_multiply(vu0_q *, vu0_q *, vu0_q *);
extern s32 timer_tick_pal(s32 *);
extern s32 timer_tick_byte(u8 *);
extern void moby_delete_pal(Moby *);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern void func_00474368(Moby *, s32, s32);
extern void moby_damage_sphere(Moby *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern void ground_blast_draw(Moby *);
extern void ground_blast_spawn_ring(vu0_q, vu0_q);
extern void ground_blast_throw_dirt(vu0_q);
extern void ground_blast_spawn_shot_debris(Moby *, vu0_q, vu0_q);
extern void ground_blast_spawn_debris(Moby *, vu0_q *);
extern vu0_q quaternion_half_turn_between(void *, vu0_q, vu0_q, s32);

/* A point moved along an axis. */
static __inline__ vu0_q along(vu0_q from, const vu0_q *axis, f32 far) {
    return vu0_add_xyz(from, vu0_scale_xyz(*axis, vu0_float_x(far)));
}

static __inline__ void copy(vu0_q *to, vu0_q from) {
    *to = from;
}

/* The distance of two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q delta = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(delta, delta), vu0_ones()), saved));
}

/* Runs a blast: throws up dirt, leaves a scorched mark and shakes the near players' views, then hurts what is near while it fades. */
void ground_blast_update(Moby *moby) {
    Vars *vars = moby->pvars;
    Hero *hero;
    s32 i;

    switch (moby->state) {
    case 0:
        moby->state = 1;
        vars->damage_frames = 17;
        vars->f2C = 0.8000001f;
        vars->f30 = 0x7F;
        vars->life_frames = 33;
        if (vars->has_effects != 0) {
            vu0_q *axes;
            s32 k;
            vu0_q turn, spin, xy, zw, a, b, out;

            ground_blast_spawn_debris(moby, &moby->position);
            ground_blast_spawn_shot_debris(moby, 0, vars->normal);
            axes = moby->basis;
            for (k = 0; k < 7; k++) {
                vu0_q place;
                f32 far = rand_range_pal(0.0f, 5.0f);

                place = along(moby->position, &moby->basis[0], far);
                far = rand_range_pal(0.0f, 5.0f);
                place = along(place, &axes[1], far);
                ground_blast_throw_dirt(place);
            }
            xy = vu0_pair_const_q(0, 0);
            zw = vu0_pair_const_q(0x3F800000, 0);
            turn = quaternion_half_turn_between(&D_00223220, vars->normal, vu0_join(xy, zw), 1);
            spin = vu0_axis_quat(vars->normal, rand_angle_pal() * 0.5f);
            copy(&a, turn);
            copy(&b, spin);
            quat_multiply(&out, &a, &b);
            vars->f10 = out;
            ground_blast_spawn_ring(moby->position, vars->f10);
        }
        hero = hero_list_full_pal;
        for (i = 0; i < *hero_count_ptr; i++, hero = &hero_list_full_pal[i]) {
            if (hero->is_local != 0 && distance(hero->position, moby->position) < 15.0f) {
                Slot *slots = cameras;

                slots[hero->methods->get_view_index(hero)].f20 = 0.45f;
                slots[hero->methods->get_view_index(hero)].f28 = 33;
                slots[hero->methods->get_view_index(hero)].f2C = 0;
            }
        }
    case 1:
        vu0_resize_copy(vars->f50, (1.0f - vars->damage_frames / 17.0f) * 10.0f);
        moby_damage_sphere(moby, moby->position, 1, 0, 9.0f, vars->damage, 1.0f, 1, 0);
        if (timer_tick_pal(&vars->damage_frames)) {
            func_00474368(moby, 2, -1);
        }
    case 2:
        callback_list_append_pal(&D_L01_00222B98, ground_blast_draw, moby);
        if (timer_tick_byte(&vars->life_frames)) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 3:
        moby_delete_pal(moby);
        break;
    }
}
