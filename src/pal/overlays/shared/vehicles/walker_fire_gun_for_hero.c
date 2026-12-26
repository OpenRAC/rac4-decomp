/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u32 flags;
    u8 pad4[0x14C];
    vu0_q speed;
    u8 pad160[0x2DB0];
    s32 player_index;
} Guber;

typedef struct {
    u8 pad0[0x2B0];
    Moby *body;
    u8 pad2B4[4];
    Guber *driver;
    u8 pad2BC[0x22];
    u8 side;
} Rig;

typedef struct {
    s32 id;
    u8 pad4[0x2EF0];
    Rig *rig;
} Hero;

typedef struct {
    u8 pad0[4];
    u8 held;
    u8 pad5[2];
    u8 side;
    u8 pad8[0x10];
    Hero *hero;
    u8 pad1C[0x24];
    vu0_q goal;
} Request;

typedef struct {
    u8 pad0[0x8C];
    Moby *target;
    u8 pad90[0x10];
    vu0_q speed;
    f32 delay;
} Lock;

typedef struct {
    u8 pad0[0x180];
    Lock lock;
} Vars;

typedef struct {
    u8 pad0[0x46];
    u8 kind;
} Model;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    Model *model;
    u8 pad28[0x68];
    s32 owner;
    u8 pad94[0x18];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q axes[3];
};

typedef struct {
    u8 pad0[0x14];
    f32 height;
} Health;


typedef struct {
    u8 pad0[0x250];
    vu0_q speed;
} Vehicle;

typedef struct {
    u8 pad0[0x120];
    vu0_q speed;
} Motion;

typedef struct {
    u8 pad0[0xA0];
    vu0_q speed;
} Mover;

extern s32 guber_uid_type_shift;
extern u32 guber_uid_type_mask;
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern Motion *moby_get_motion_vars_pal(Moby *);
extern Health *moby_get_damage_vars_pal(Moby *);
extern Guber *moby_get_guber(Moby *);
extern Moby *walker_spawn_shot(Moby *, s32, vu0_q, vu0_q, Hero *, Request *, s32);
extern Mover *func_L01_00599FA8(Moby *);
extern Vehicle *vehicle_find_by_moby(Moby *);

/* Distance between two points. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* A point above an object, along its own axis. */
static __inline__ void above(vu0_q *out, Moby *moby, f32 height) {
    *out = vu0_add_xyz(moby->position, vu0_scale_xyz(moby->axes[2], vu0_float_x(height)));
}

/* A player, or none if he is out of the game. */
static __inline__ Guber *in_game(Guber *guber) {
    Guber *player = NULL;

    if (guber != NULL) {
        player = ((guber->flags & guber_uid_type_mask) >> guber_uid_type_shift) == 0 ? guber : NULL;
    }
    return player;
}

/* The way from one point to another. */
static __inline__ vu0_q way_to(vu0_q a, vu0_q b) {
    return vu0_sub_xyz(b, a);
}

/* Fires a shot from one side of a vehicle: straight at a point, or ahead of a moving target. */
void walker_fire_gun_for_hero(Request *request, s32 unused, Moby *target) {
    Hero *hero = request->hero;
    s32 number;
    Vars *vars;
    vu0_q from;
    vu0_q spot;
    vu0_q way;
    vu0_q speed;
    Moby *shot;
    Guber *player;

    number = -1;
    if (hero->rig == NULL) {
        return;
    }
    vars = hero->rig->body->vars;
    if (hero->rig->driver != NULL) {
        number = hero->rig->driver->player_index;
    }
    if (request->held == 0) {
        hero->rig->side = request->side;
    }
    moby_joint_world_position_pal(hero->rig->body, request->side + 4, &from);
    if (target != NULL) {
        if (target == vars->lock.target) {
            Lock *lock = &vars->lock;
            f32 delay = lock->delay - 0.0f;
            f32 time = length_of(vu0_sub_xyz(request->goal, from)) / 1.8000001f * delay;

            request->goal = vu0_add_xyz(request->goal, vu0_scale_xyz(lock->speed, vu0_float_x(time)));
            way = vu0_sub_xyz(request->goal, from);
            way = vu0_resize_at(&way, 1.8000001f);
        } else {
            Health *health = moby_get_damage_vars_pal(target);
            f32 height = 0.1f;
            f32 far;
            vu0_q gap;

            if (health != NULL) {
                height = health->height;
            }
            above(&spot, target, height);
            speed = 0;
            player = in_game(moby_get_guber(target));
            if (player != NULL) {
                speed = vu0_add_zf(player->speed, 0x3C75C28F);
            } else if (target != NULL && target->model != NULL && target->model->kind == 13) {
                speed = vehicle_find_by_moby(target)->speed;
            } else {
                Motion *motion = moby_get_motion_vars_pal(target);

                if (motion != NULL) {
                    speed = motion->speed;
                } else {
                    Mover *mover = func_L01_00599FA8(target);

                    if (mover != NULL) {
                        speed = mover->speed;
                    }
                }
            }
            gap = vu0_sub_xyz(spot, from);
            far = length_of(gap);
            if (far > 0.0f) {
                f32 pace = 15.0f / far;
                f32 share = 1.8000001f / far;

                speed = vu0_scale_xyz(speed, vu0_float_x(pace));
                way = vu0_scale_xyz(gap, vu0_float_x(share));
            } else {
                speed = vu0_scale_xyz(speed, vu0_const_x(0x41700000));
                way = vu0_resize_at(&gap, 1.8000001f);
            }
            way = vu0_add_xyz(way, speed);
        }
    } else {
        way = way_to(from, request->goal);
        way = vu0_resize_at(&way, 1.8000001f);
    }
    shot = walker_spawn_shot(hero->rig->body, request->side + 4, from, way, hero, request, number);
    if (shot != NULL) {
        shot->owner = hero->id;
    }
}
