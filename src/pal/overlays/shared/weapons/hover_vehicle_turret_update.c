/* cflags: @divpad -mvu0-use-vf0-vf5 -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_04.h"
#include "names/pal/levels.h"

typedef struct Hero Hero;
typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x4C];
    void *(*manager)(Hero *);
} HeroOps;

typedef struct {
    u8 pad000[0x1A0];
    s32 held;
} Pad;

struct Hero {
    u8 pad0000[0x14];
    HeroOps *ops;
    u8 pad0018[0x3A2];
    s16 input_lock_timer;
    u8 pad03BC[0x22B1];
    u8 driving;
    u8 pad266E[0x88E];
    vu0_q *camera;
    Pad *pad;
};

typedef struct {
    u8 pad000[0x2B0];
    Moby *body;
    u8 pad2B4[4];
    Hero *hero;
    u8 pad2BC[0x22];
    u8 side;
    u8 pad2DF[9];
    f32 health;
} Vehicle;

typedef struct {
    u8 pad000[0x2D0];
    Vehicle *vehicle;
    u8 pad2D4[0x42];
    u8 gun_delay;
    u8 rocket_delay;
    u8 pad318[0x16];
    s8 f32E;
    u8 pad32F[3];
    s16 target_index;
    u8 pad334[0x3F1];
    s8 f725;
} HoverTurretVars;

typedef struct {
    u8 pad00[0x10];
    s32 f10;
} TurretMobyClass;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    TurretMobyClass *shape;
    u8 pad28[0x3F];
    u8 f67;
    u8 pad68[0x30];
    s32 collision;
    u8 pad9C[0x10];
    HoverTurretVars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
    u8 padF0[0x10];
};

extern s32 is_multiplayer, local_play_mode;
extern u8 D_00223220[];
f32 D_L04_00221B14 = 0.034906585f;
extern vu0_q hover_vehicle_muzzle_offsets[];
vu0_q *hover_vehicle_muzzle_offsets_ptr = hover_vehicle_muzzle_offsets;
extern Moby *moby_array;

extern s32 timer_tick_byte(u8 *);
extern void moby_joint_world_matrix_pal(Moby *, s32, vu0_q *);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern void moby_get_aim_point(Moby *, vu0_q *, s32);
extern Moby *weapon_target_get(Hero *, vu0_q *, vu0_q *, s32, s32, f32, f32, f32, f32, f32);
extern s32 shot_net_note_fired(Hero *, s32, u8, Moby *, vu0_q *, s32);
extern void target_marker_add(void *, Moby *, s32, f32, vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* Distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(a, b);
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(d), vu0_ones(), acc), saved));
}

/* Degrees to radians. */
static __inline__ f32 radians(f32 degrees) {
    return degrees * 0.017453292f;
}

/* A point of a bone in the world. */
static __inline__ vu0_q place(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

/* A point ahead of another, a quarter along an axis. */
static __inline__ vu0_q above(vu0_q v, const vu0_q *m) {
    return vu0_add_xyz(v, vu0_scale_xyz(m[2], vu0_const_x(0x3E800000)));
}

/* The vehicle's gun turret: looks for a target ahead and marks it on the driver's screen, fires the guns of the two sides in turn on one button and a rocket on the other. */
void hover_vehicle_turret_update(Moby *moby) {
    HoverTurretVars *vars = moby->vars;
    Vehicle *vehicle = vars->vehicle;
    Hero *hero = vehicle->hero;
    vu0_q way, from, aim, shot;
    f32 wide, tall;
    Moby *target;

    if (hero->driving == 0 || vehicle->health <= 0.0f || moby->f67 == 10 || moby->f67 == 11 || moby->f67 == 7
        || moby->f67 == 8) {
        return;
    }
    moby->collision = 0;
    way = moby->basis[0];
    way = vu0_set_z(way, vu0_const_x(0));
    vu0_normalize(&way);
    wide = 60.0f;
    from = above(moby->position, moby->basis);
    if (is_multiplayer == 1) {
        wide = 30.0f;
    }
    tall = 15.0f;
    if (is_multiplayer == 1) {
        tall = 10.0f;
    }
    target = weapon_target_get(hero, &from, &way, 0, 0, radians(tall), radians(wide), 70.0f, 0.2617994f, 0.17453292f);
    moby->collision = moby->shape->f10;
    if (target != 0) {
        f32 far = distance(*hero->camera, target->position) / 150.0f;
        Moby *body;

        moby_get_aim_point(target, &aim, 0);
        body = vehicle->body;
        far = fabs_asm(0.9f - far * 0.65f);
        if (hero->driving != 0) {
            target_marker_add(hero->ops->manager(hero), body, 0xFF0F0FFF, far, &aim, 0x26, -1, 4, 0.0f, 90.0f, 0.5f, 0.5f,
                              40.0f, 40.0f);
        }
    } else {
        vu0_q m[4];

        moby_joint_world_matrix_pal(moby, vehicle->side + 0xE, m);
        from = place(hover_vehicle_muzzle_offsets_ptr[vehicle->side], m);
        way = vector_from_angles_pal(D_00223220, 64.0f, 0.0f, D_L04_00221B14);
        way = vu0_turn(way, moby->basis);
        aim = vu0_add_xyz(from, way);
    }
    if (hero->input_lock_timer == 0 && (hero->pad->held & 0x28) && vars->gun_delay == 0) {
        shot_net_note_fired(hero, 7, vehicle->side, target, &aim, 0);
        vehicle->side ^= 1;
        vars->gun_delay = 3;
    }
    timer_tick_byte(&vars->gun_delay);
    if (is_multiplayer != 0 || local_play_mode != 0) {
        return;
    }
    if (target != 0) {
        if (vars->target_index >= 0) {
            vars->target_index = target - moby_array;
        } else {
            vars->target_index = target - moby_array;
            vars->f32E = 0;
            vars->f725 = 0;
        }
    } else if (vars->target_index >= 0) {
        vars->target_index = -1;
        vars->f725 = 25;
    }
    if (hero->input_lock_timer == 0 && (hero->pad->held & 4) && vars->rocket_delay == 0) {
        moby_joint_world_position_pal(moby, 12, &from);
        shot = vu0_resize_copy(vu0_sub_xyz(aim, from), 1.8000001f);
        shot_net_note_fired(hero, 8, 0, target, &shot, 1);
        vars->rocket_delay = 50;
    }
    timer_tick_byte(&vars->rocket_delay);
}
