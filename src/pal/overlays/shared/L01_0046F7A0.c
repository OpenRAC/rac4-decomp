/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    u8 pad0[0x20];
    vu0_q front;
    u8 pad30[0x40 - 0x30];
    vu0_q up;
    u8 pad50[0xA0 - 0x50];
    vu0_q place;
    u8 padB0[0x266D - 0xB0];
    u8 is_local;
    u8 pad266E[0x26E4 - 0x266E];
    s32 items;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Moby *moby;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    void *pad;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 index;
} Player;

typedef struct {
    u8 pad0[0x38];
    s32 rumble;
    u8 pad3C[0x40 - 0x3C];
    Player *player;
    u8 pad44[0x48 - 0x44];
    s32 shell;
    u8 pad4C[0x4E - 0x4C];
    u8 near_wall;
} LobWeaponVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    LobWeaponVars *vars;
    u8 padB0[8];
    Moby *owner;
    u8 padBC[0x100 - 0xBC];
};

typedef struct {
    u8 pad0[0x26];
    u8 flags;
    u8 pad27;
    u8 level;
    u8 pad29[0x30 - 0x29];
    s32 id;
    f32 point[3];
    f32 direction[3];
} Shot;

typedef struct Body {
    u8 pad0[0x14];
    struct {
        u8 pad0[0x10];
        Moby *(*f10)(struct Body *);
    } *f14;
} Body;

typedef struct {
    u8 pad0[0x210];
    u16 shots_fired[8][9];
} Counts;

extern Counts match_state;
extern s32 multiplayer_match_mode;
extern s32 guber_uid_none;
f32 weapon9_lob_max_range_l01 = 12.0f;
f32 weapon9_lob_min_range_l01 = 1e-05f;
f32 D_L01_0022199C = 35.0f;
f32 lob_throw_speed = 15.0f;
extern vu0_q collision_hit_point;
extern vu0_q coll_normal;
extern s32 weapon9_lob_thrown_flags[];
extern u8 weapon9_lob_fire_rumble[];
extern s32 rumble_start(void *, void *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern void moby_set_anim_flags(Moby *, s32, s32, s32, f32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void throw_solve_velocity(Player *, vu0_q *, vu0_q *, Moby *, s32, f32, f32, f32, f32);
extern Body *guber_find_by_id(s32);
extern void hero_equip_item_mobys(Player *, s32);
extern s32 weapon_get_stat_column(s32);
extern void omega_mod_unlock(s32, s32, s32, s32);
extern s32 omega_mod_allows_weapon_pal(s32, s32);
extern s32 weapon_get_omega_mod(s32, s32);
extern s32 weapon9_lob_shot_spawn(Moby *, vu0_q *, vu0_q *, Player *);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Three floats as a vector. */
#define VEC(p)                                                            \
    ({                                                                    \
        const f32 *v_ = (p);                                              \
        join(vu0_load_pair(v_[0], v_[1]), vu0_load_pair(v_[2], 0));       \
    })

/* Finds the moby of a network id. */
static __inline__ Moby *moby_of(s32 id) {
    Body *body = guber_find_by_id(id);

    return body ? body->f14->f10(body) : 0;
}

/* A stand-in target at a point, or at the moby of a network id. It is read by the caller after the return, as on the disc, which gives its stack slot to later locals. */
static __inline__ Moby *target_of(vu0_q point, s32 id) {
    Moby aim;

    aim.position = point;
    if (id != guber_uid_none) {
        Moby *target = moby_of(id);

        if (target != 0) {
            aim.position = target->position;
        }
    }
    return &aim; /* FAKEMATCH: the address of a local of an inline: its stack slot is free again after the return, which gives it to the next saved[] (function.c, temp slots); an out parameter keeps the two addresses in saved registers. */
}

/* The number 1 in the first lane. */
static __inline__ vu0_q one(void) {
    return vu0_lit_x(1.0f);
}

static __inline__ s32 below(f32 a, f32 b) {
    return a < b;
}

/* Throws a shell from the muzzle: counts it, takes the level of a remote player's weapon over, aims along the given
   direction or at the target. With a wall close in front, the shell starts at the wall and bounces up from it. */
void weapon9_lob_fire(Moby *moby, Player *player, Shot *shot, vu0_q muzzle) {
    vu0_q velocity, place, normal, way, spot;
    LobWeaponVars *vars = moby->vars;
    s32 acc;

    match_state.shots_fired[player->index][weapon_get_stat_column(9)]++;
    if (player->is_local == 0) {
        moby_joint_world_position_pal(moby, 0, &muzzle);
        if ((u8)below(vec_z(muzzle), vu0_lane_z(player->place) + 0.2f)) {
            muzzle = vu0_set_z(muzzle, vu0_float_x(vu0_lane_z(player->place) + 0.2f));
        }
        if (multiplayer_match_mode == 1) {
            u8 level = shot->level / 10;

            if (level != 0 && weapon_get_omega_mod(player->items, 9) != level && omega_mod_allows_weapon_pal(9, level) != 0) {
                omega_mod_unlock(player->items, level, -1, 9);
            }
        }
    }
    spot = muzzle;
    place = muzzle;
    if (shot->flags & 0x80) {
        velocity = VEC(shot->direction);
    } else {
        Moby *target = target_of(VEC(shot->point), shot->id);

        throw_solve_velocity(player, &velocity, &place, target, 0, weapon9_lob_min_range_l01, weapon9_lob_max_range_l01, lob_throw_speed * 0.020000001f, D_L01_0022199C * 0.00040000002f);
    }
    way = velocity;
    if (vars->near_wall) {
        Vector start, end;

        start.q = vu0_sub_xyz(muzzle, vu0_scale_xyz(player->front, one()));
        end.q = vu0_add_xyz(muzzle, vu0_scale_xyz(player->front, vu0_const_x(0x3E800000)));
        if (coll_test_line(&start.q, &end.q, 0, vars->player->moby, 0)) {
            vu0_q away;

            normal = coll_normal;
            vu0_normalize(&normal);
            away = normal;
            spot = vu0_add_xyz(collision_hit_point, vu0_scale_xyz(away, vu0_const_x(0x3DCCCCCD)));
            vector_random_speed_pal(&way, 0.0f, 0.2f);
            way = vu0_add_xyz(way, vu0_add_xyz(away, vu0_scale_xyz(player->up, one())));
            way = vu0_resize_at_acc(&way, 0.20000002f, &acc);
        }
    }
    weapon9_lob_thrown_flags[player->index] = 1;
    hero_equip_item_mobys(player, -1);
    vars->rumble = rumble_start(weapon9_lob_fire_rumble, player->pad);
    moby_set_anim_flags(moby, 2, 2, 0, 0.0f);
    sound_play_moby_pal(1, 0, moby);
    vars->shell = weapon9_lob_shot_spawn(moby->owner, &spot, &way, vars->player);
}
