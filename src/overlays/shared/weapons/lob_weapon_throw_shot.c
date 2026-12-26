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
    u8 padB0[0x1AE0 - 0xB0];
    s32 view_mode;
    u8 pad1AE4[0x266D - 0x1AE4];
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
    u8 pad0[0x30];
    f32 wait;
    u8 pad34[8];
    s32 rumble;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[8];
    Moby *owner;
    u8 padBC[0x100 - 0xBC];
};

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x26 - 8];
    u8 flags;
    u8 pad27;
    u8 level;
    u8 pad29[0x30 - 0x29];
    s32 id;
    f32 point[3];
    f32 direction[3];
} LobShotMessage;

typedef struct GuberBody {
    u8 pad0[0x14];
    struct {
        u8 pad0[0x10];
        Moby *(*f10)(struct GuberBody *);
    } *f14;
} GuberBody;

typedef struct {
    u8 pad0[0x210];
    u16 shot_counts[8][9];
} MatchShotCounts;

extern MatchShotCounts match_state;
extern s32 multiplayer_match_mode;
extern s32 guber_uid_none;
f32 throw_aim_max_range = 16.0f;
f32 throw_min_range = 1e-05f;
f32 throw_gravity = 16.0f;
f32 player_throw_speed = 16.0f;
f32 lob_weapon_shot_speed = 24.0f;
extern s32 lob_weapon_thrown_flags[];
extern u8 lob_weapon_rumble_pattern[];
extern s32 weapon_get_stat_column(s32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern s32 weapon_get_omega_mod(s32, s32);
extern s32 omega_mod_allows_weapon(s32, s32);
extern void omega_mod_unlock(s32, s32, s32, s32);
extern GuberBody *guber_find_by_id(s32);
extern void throw_solve_velocity(Player *, vu0_q *, vu0_q *, Moby *, s32, f32, f32, f32, f32);
extern void weapon_point_keep_above_ground(vu0_q *, Player *);
extern f32 weapon_get_fire_interval(s32);
extern void hero_equip_item_mobys(Player *, s32);
extern s32 rumble_start(void *, void *);
extern void moby_set_anim_flags(Moby *, s32, s32, s32, f32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern s32 lob_weapon_bomb_spawn(Moby *, vu0_q *, vu0_q *, s32, Moby *, Player *, s32, s32);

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
    GuberBody *body = guber_find_by_id(id);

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

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Throws a shot from the muzzle: counts it, takes the level of a remote player's weapon over, aims along the given direction or at the target, and in single player keeps the throw below a top speed. */
void lob_weapon_throw_shot(Moby *moby, Player *player, LobShotMessage *shot, vu0_q muzzle) {
    vu0_q velocity, place, way;
    Vars *vars = moby->vars;

    match_state.shot_counts[player->index][weapon_get_stat_column(7)]++;
    if (player->is_local == 0) {
        moby_joint_world_position(moby, 0, &muzzle);
        weapon_point_keep_above_ground(&muzzle, player);
        if (multiplayer_match_mode == 1 && player->is_local == 0) {
            u8 level = shot->level / 10;

            if (level != 0 && weapon_get_omega_mod(player->items, 7) != level && omega_mod_allows_weapon(7, level) != 0) {
                omega_mod_unlock(player->items, level, -1, 7);
            }
        }
    }
    place = muzzle;
    if (shot->flags & 0x80) {
        velocity = VEC(shot->direction);
    } else {
        Moby *target = target_of(VEC(shot->point), shot->id);
        f32 speed = 6.5f;

        if (player->view_mode != 0) {
            speed = throw_aim_max_range;
        }
        if (multiplayer_match_mode == 1) {
            throw_solve_velocity(player, &velocity, &place, target, 0, throw_min_range, speed, lob_weapon_shot_speed * 0.016666668f, throw_gravity * 0.00027777778f);
        } else {
            throw_solve_velocity(player, &velocity, &place, target, 0, throw_min_range, speed, player_throw_speed * 0.016666668f, throw_gravity * 0.00027777778f);
        }
    }
    way = velocity;
    lob_weapon_thrown_flags[player->index] = 1;
    hero_equip_item_mobys(player, -1);
    vars->rumble = rumble_start(lob_weapon_rumble_pattern, player->pad);
    moby_set_anim_flags(moby, 2, 2, 0, 0.0f);
    sound_play_moby(0, 0, moby);
    if (length_of(way) > 0.5f && multiplayer_match_mode != 1) {
        way = vu0_resize_copy(way, 0.36666667f);
    }
    way = vu0_set_z(way, vu0_float_x(vec_z(way) + 0.03f));
    lob_weapon_bomb_spawn(moby, &muzzle, &way, 0, player->moby, player, shot->f4, 0);
    vars->wait = weapon_get_fire_interval(7);
}
