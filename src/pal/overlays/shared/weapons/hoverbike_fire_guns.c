/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q q;
} Vector;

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
    Moby *moby;
    u8 pad2B4[4];
    Hero *hero;
    u8 pad2BC[0x22];
    u8 gun_side;
    u8 pad2DF[9];
    f32 health;
} Vehicle;

typedef struct {
    u8 pad000[0x170];
    Vehicle *vehicle;
    u8 pad174[0x59];
    u8 f1CD;
    u8 pad1CE[0x32];
    u8 fire_cooldown;
} HoverbikeGunVars;

typedef struct {
    u8 pad00[0x10];
    s32 f10;
} HoverbikeMobyClass;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    HoverbikeMobyClass *shape;
    u8 pad28[0x3F];
    u8 f67;
    u8 pad68[0x30];
    s32 collision;
    u8 pad9C[0x10];
    HoverbikeGunVars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
};

typedef struct {
    u8 pad00[0x14];
    f32 height;
} Target;

extern Target *moby_get_damage_vars_pal(Moby *);
extern s32 timer_tick_byte(u8 *);
extern Moby *weapon_target_get(Hero *, vu0_q *, vu0_q *, s32, s32, f32, f32, f32, f32, f32);
extern s32 shot_net_note_fired(Hero *, s32, u8, Moby *, vu0_q *, s32);
extern void target_marker_add(void *, Moby *, s32, f32, vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void hoverbike_update_gun_camera(Moby *, HoverbikeGunVars *);

/* Distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b)
{
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(a, b);
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(d), vu0_ones(), acc), saved));
}

/* A point above an object, along its own axis. */
static __inline__ void above(vu0_q *out, Moby *moby, f32 height)
{
    *out = vu0_add_xyz(moby->position, vu0_scale_xyz(moby->basis[2], vu0_float_x(height)));
}

/* The vehicle's gun: looks for a target ahead, marks it on the driver's screen, and fires from the two sides in turn. */
void hoverbike_fire_guns(Moby *moby)
{
    HoverbikeGunVars *vars = moby->vars;
    Vehicle *vehicle = vars->vehicle;
    Hero *hero = vehicle->hero;
    vu0_q from, aim;
    Vector way;
    Moby *target;

    if (vars->f1CD != 0x40 && vars->f1CD != 0x7F) {
        hoverbike_update_gun_camera(moby, vars);
    }
    if (hero->driving == 0 || vehicle->health <= 0.0f || moby->f67 == 10 || moby->f67 == 11 || moby->f67 == 7
        || moby->f67 == 8 || moby->state == 3) {
        return;
    }
    moby->collision = 0;
    way.q = vehicle->moby->basis[0];
    from = vu0_add_xyz(moby->position, vu0_scale_xyz(vehicle->moby->basis[2], vu0_const_x(0x3F000000)));
    target = weapon_target_get(hero, &from, &way.q, 0, 0, 0.08726646f, 0.34906584f, 70.0f, 0.6981317f, 0.2617994f);
    moby->collision = moby->shape->f10;
    if (target != 0) {
        f32 scale = distance(*hero->camera, target->position) / 150.0f;
        Target *info = moby_get_damage_vars_pal(target);
        f32 height = 0.1f;

        if (info != 0) {
            height = info->height;
        }
        above(&aim, target, height);
        scale = fabs_asm(0.9f - scale * 0.65f);
        if (hero->driving != 0) {
            target_marker_add(hero->ops->manager(hero), moby, 0xFF0F0FFF, scale, &aim, 0x26, -1, 4, 0.0f, 90.0f, 0.5f, 0.5f,
                              40.0f, 40.0f);
        }
    } else {
        aim = vu0_add_xyz(from, vu0_scale_apart_xyz(way.q, vu0_const_x(0x428C0000)));
    }
    if ((hero->pad->held & 0x28) && vars->fire_cooldown == 0 && hero->input_lock_timer == 0) {
        shot_net_note_fired(hero, 0x11, vehicle->gun_side, target, &aim, 0);
        vehicle->gun_side ^= 1;
        vars->fire_cooldown = 3;
    }
    timer_tick_byte(&vars->fire_cooldown);
}
