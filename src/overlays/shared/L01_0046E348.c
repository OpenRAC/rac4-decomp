/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;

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
    u8 pad3C[4];
    Player *player;
    u8 pad44[4];
    s32 f48;
    u8 pad4C[2];
    u8 f4E;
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
f32 weapon9_lob_max_range = 12.0f;
f32 weapon9_lob_min_range = 1e-05f;
f32 lob_gravity = 35.0f;
f32 lob_throw_speed = 15.0f;
extern vu0_q collision_hit_point;
extern vu0_q coll_normal;
extern s32 weapon9_lob_thrown_flags[];
extern u8 weapon9_lob_fire_rumble[];
extern s32 weapon_get_stat_column(s32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern s32 weapon_get_omega_mod(s32, s32);
extern s32 omega_mod_allows_weapon(s32, s32);
extern void omega_mod_unlock(s32, s32, s32, s32);
extern Body *guber_find_by_id(s32);
extern void throw_solve_velocity(Player *, vu0_q *, vu0_q *, Moby *, s32, f32, f32, f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern void vector_random_speed(vu0_q *, f32, f32);
extern void hero_equip_item_mobys(Player *, s32);
extern s32 rumble_start(void *, void *);
extern void moby_set_anim_flags(Moby *, s32, s32, s32, f32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern s32 weapon9_lob_shot_spawn(Moby *, vu0_q *, vu0_q *, Player *);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Once the vector itself. */
static __inline__ vu0_q whole(vu0_q v) {
    return vu0_scale_xyz(v, vu0_const_x(0x3F800000));
}

/* Whether a is less than b. */
static __inline__ s32 below(f32 a, f32 b) {
    s32 r = 1;

    if (!(a < b)) {
        r = 0;
    }
    return (u8)r;
}

/* Three floats as a vector. */
#define VEC(p)                                                            \
    ({                                                                    \
        const f32 *v_ = (p);                                              \
        join(vu0_load_pair(v_[0], v_[1]), vu0_load_pair(v_[2], 0));       \
    })

/* The point a quarter of a front vector ahead of v. */
static __inline__ void ahead(vu0_q *out, vu0_q v, vu0_q front) {
    *out = vu0_add_xyz(v, vu0_scale_xyz(front, vu0_const_x(0x3E800000)));
}

/* The point a whole front vector behind v. */
static __inline__ void behind(vu0_q *out, vu0_q v, vu0_q front) {
    *out = vu0_sub_xyz(v, whole(front));
}

/* Finds the moby of a network id. */
static __inline__ Moby *moby_of(s32 id) {
    Body *body = guber_find_by_id(id);

    return body ? body->f14->f10(body) : 0;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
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

/* Fires a shot from the muzzle: counts it, takes the level of a remote player's weapon over, aims along the given direction or at the target, and starts from the wall when there is one at the muzzle. */
void weapon9_lob_fire(Moby *moby, Player *player, Shot *shot, vu0_q muzzle) {
    vu0_q velocity, place, from, to, normal, way, start;
    LobWeaponVars *vars = moby->vars;

    match_state.shots_fired[player->index][weapon_get_stat_column(9)]++;
    if (player->is_local == 0) {
        f32 low;

        moby_joint_world_position(moby, 0, &muzzle);
        low = vu0_load_f((f32 *)&player->place + 2) + 0.2f;
        if (below(vec_z(muzzle), low)) {
            muzzle = vu0_set_z(muzzle, vu0_float_x(low));
        }
        if (multiplayer_match_mode == 1) {
            u8 level = shot->level / 10;

            if (level != 0 && weapon_get_omega_mod(player->items, 9) != level && omega_mod_allows_weapon(9, level) != 0) {
                omega_mod_unlock(player->items, level, -1, 9);
            }
        }
    }
    start = muzzle;
    place = muzzle;
    if (shot->flags & 0x80) {
        velocity = VEC(shot->direction);
    } else {
        Moby *target = target_of(VEC(shot->point), shot->id);

        throw_solve_velocity(player, &velocity, &place, target, 0, weapon9_lob_min_range, weapon9_lob_max_range, lob_throw_speed * 0.016666668f, lob_gravity * 0.00027777778f);
    }
    way = velocity;
    if (vars->f4E != 0) {
        behind(&from, muzzle, player->front);
        ahead(&to, muzzle, player->front);
        if (coll_test_line(&from, &to, 0, vars->player->moby, 0) != 0) {
            normal = unit_of(coll_normal);
            start = vu0_add_xyz(collision_hit_point, vu0_scale_xyz(normal, vu0_const_x(0x3DCCCCCD)));
            vector_random_speed(&way, 0.0f, 0.2f);
            way = vu0_add_xyz(way, vu0_add_xyz(normal, whole(player->up)));
            way = vu0_resize_copy(way, 0.16666667f);
        }
    }
    weapon9_lob_thrown_flags[player->index] = 1;
    hero_equip_item_mobys(player, -1);
    vars->rumble = rumble_start(weapon9_lob_fire_rumble, player->pad);
    moby_set_anim_flags(moby, 2, 2, 0, 0.0f);
    sound_play_moby(1, 0, moby);
    vars->f48 = weapon9_lob_shot_spawn(moby->owner, &start, &way, vars->player);
}
