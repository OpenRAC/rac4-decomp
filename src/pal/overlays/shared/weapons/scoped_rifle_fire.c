/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;
typedef struct Shot Shot;

typedef struct {
    u8 pad0[0x40];
    vu0_q up;
    u8 pad50[0x634 - 0x50];
    void *f634;
    u8 pad638[0x1AE0 - 0x638];
    s32 view_mode;
    u8 pad1AE4[0x25CC - 0x1AE4];
    s32 state;
    u8 pad25D0[0x266D - 0x25D0];
    u8 is_local;
    u8 pad266E[0x26E4 - 0x266E];
    s32 inventory;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Moby *moby;
    u8 pad2EF4[0x2EFC - 0x2EF4];
    vu0_q *view_camera;
    u8 pad2F00[0x2FB0 - 0x2F00];
    f32 damage_multiplier;
} Player;

typedef struct {
    u8 pad0[0x20];
    s32 light_handle;
    s32 light_frames;
    u8 pad28[0x40 - 0x28];
    Player *player;
    u8 pad44[0x50 - 0x44];
    vu0_q way;
} RifleFireVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    RifleFireVars *vars;
    u8 padB0[0xE0 - 0xB0];
    vu0_q up_direction;
};

struct Shot {
    u8 pad0[0xA8];
    void (*start)(Shot *);
    u8 padAC[0xB8 - 0xAC];
    Moby *owner;
};

typedef struct {
    vu0_q q;
} Point;

extern s32 multiplayer_match_mode;
extern vu0_q collision_hit_point;
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void point_light_remove(s32);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern f32 weapon_get_level_value(s32, s32, s32, s32);
extern f32 weapon_get_shot_speed(s32);
extern void scoped_rifle_splash_damage(Moby *, vu0_q, f32);
extern void effect_spawn_orange_burst(vu0_q);
extern Shot *scoped_rifle_shot_spawn(vu0_q, vu0_q, vu0_q, vu0_q, Player *, s32, Moby *, s32, s32, s32);
extern void ray_flash_spawn(vu0_q, vu0_q, vu0_q, s32, f32);
extern void ray_flash_spawn_on_joint(Moby *, s32, vu0_q, vu0_q, s32, f32);
extern s32 point_light_add_dynamic_pal(vu0_q *, f32, u32, f32);

/* Whether a player holds the weapon itself. */
static __inline__ s32 holds(Player *player) {
    s32 r = 0;
    if (player != 0) {
        r = player->state == 0x1D;
    }
    return r;
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_reduce_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* The way from one point to another. */
static __inline__ vu0_q between(const vu0_q *from, const vu0_q *to) {
    vu0_q start = *from;
    return vu0_sub_xyz(*to, start);
}

/* The same, stored. */
static __inline__ void unit_at(vu0_q *to, vu0_q v) {
    *to = v;
    vu0_normalize(to);
}

/* A vector made one long. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

/* A point set to its own height less a step. */
static __inline__ vu0_q lowered(vu0_q v, f32 by) {
    return vu0_set_z(v, vu0_float_x(vec_z(v) - by));
}

/* Whether the shot of a player makes its flash here. */
static __inline__ s32 flashes(Player *player) {
    s32 r = 0;
    if (player->state != 0x1D || player->is_local == 0) {
        r = 1;
    }
    return r;
}

/* Fire a player's weapon: mark the muzzle, take the way of the shot at the length the weapon has, pull the muzzle back
 * when a wall is between it and the player, make the flash for the hand or for the weapon, and create the shot.
 * Returns the point it starts from. */
vu0_q scoped_rifle_fire(Moby *moby, vu0_q position, vu0_q target, s32 kind, s32 mode) {
    RifleFireVars *vars = moby->vars;
    Player *player = vars->player;
    vu0_q point, way, here;
    Point place;
    s32 seen;
    Shot *shot;

    sound_play_moby_pal(0, 0, moby);
    point = position;
    if (multiplayer_match_mode != 1) {
        if (vars->light_handle >= 0) {
            point_light_remove(vars->light_handle);
        }
        vars->light_handle = point_light_add_dynamic_pal(&point, 10.0f, 0xFF0000FF, 0.0f);
        vars->light_frames = 25;
    }
    way = vu0_resize_copy(vars->way, weapon_get_shot_speed(5));
    seen = 1;
    if ((u8)holds(player) == 0 || multiplayer_match_mode == 1) {
        scoped_rifle_splash_damage(moby, position, weapon_get_level_value(player->inventory, 5, 0, (s32)vars->player->damage_multiplier));
        if (player->is_local != 0) {
            seen = 0;
            if (length_of(between(&position, &moby->position)) <= 2.5f) {
                if (coll_test_line(&moby->position, &position, 0, vars->player->f634, 0) != 0) {
                    vu0_q off, step;
                    here = moby->position;
                    off = vu0_sub_xyz(collision_hit_point, here);
                    step = vu0_resize_at(&off, length_of(off) - 0.05f);
                    here = moby->position;
                    position = vu0_add_xyz(here, step);
                }
            }
        }
        ray_flash_spawn_on_joint(moby, 0, unit_of(way), moby->up_direction, 3, 0.4f);
    } else {
        vu0_q aim, hand = lowered(*player->view_camera, 0.123f);
        unit_at(&aim, way);
        ray_flash_spawn(hand, aim, player->moby->up_direction, 1, 0.4f);
    }
    place.q = position;
    if (player->view_mode == 1 && (u8)holds(player) == 0 && player->is_local != 0) {
        moby_joint_world_position_pal(moby, 13, &place.q);
    }
    shot = scoped_rifle_shot_spawn(place.q, target, way, vars->player->up, vars->player, kind, moby, 0, seen, mode);
    if (shot != 0) {
        shot->owner = moby;
        if (shot->start != 0) {
            shot->start(shot);
        }
    }
    if ((u8)flashes(player)) {
        effect_spawn_orange_burst(position);
    }
    return position;
}
