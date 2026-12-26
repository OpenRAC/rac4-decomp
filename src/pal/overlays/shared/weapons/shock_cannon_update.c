/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;
typedef struct Player Player;

typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(Player *, s32, s32, s32, s32);
    u8 pad40[0xC];
    s32 (*f4C)(Player *);
} PlayerMethods;

struct Player {
    u8 pad0[0x14];
    PlayerMethods *table;
    u8 pad18[0x25CC - 0x18];
    s32 state;
    u8 pad25D0[0x265A - 0x25D0];
    u8 is_firing;
    u8 pad265B[0x266D - 0x265B];
    u8 is_local;
    u8 pad266E[0x26E4 - 0x266E];
    s32 inventory;
    u8 pad26E8[0x2E20 - 0x26E8];
    f32 health;
    u8 pad2E24[0x2F00 - 0x2E24];
    s32 f2F00;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 player_index;
    s32 team;
};

typedef struct {
    u8 pad0[0x40];
    Player *player;
    u8 f44;
    u8 f45;
    u8 upgrade_stage;
    u8 pad47;
    Moby *blast_moby;
    s32 f4C;
    s32 rumble_handle;
    u8 pad54[0xC];
    vu0_q aim_direction;
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    s32 f80;
    f32 f84;
    s16 f88;
    s16 f8A;
    f32 f8C;
} ShockCannonVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x27];
    s32 f48;
    u8 pad4C[9];
    u8 anim_flags;
    u8 pad56[0xA8 - 0x56];
    void (*update_function)(Moby *);
    ShockCannonVars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
};

typedef struct {
    f32 f0[3];
    s32 fC;
} Reach;

typedef struct {
    u8 pad0[0x28];
    u8 f28;
    u8 pad29[7];
    s32 target_uid;
    u8 pad34[0xC];
    f32 aim_direction[3];
    s32 f4C;
} FireMessage;

typedef struct {
    u8 pad0[0x10];
    s32 (*f10)(void *);
} GuberMethods;

typedef struct {
    u8 pad0[0x14];
    GuberMethods *table;
} Body;

typedef struct {
    u8 pad0[0x210];
    u16 weapon_shot_counts[1][9];
} HeroShotStats;

extern u8 D_L01_002206F1;
extern u8 D_00220648[4];
extern s32 guber_uid_none;
extern s32 multiplayer_match_mode;
extern s32 draw_callbacks;
extern HeroShotStats match_state;

extern void rumble_stop_hero(s32, s32);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern s32 timer_tick_pal(s32 *);
extern s32 timer_tick_short(s16 *);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern void moby_set_anim_flags(Moby *, s32, s32, s32, f32);
extern void func_00474368(Moby *, s32, s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern Body *guber_find_by_id(s32);
extern s32 hero_peek_weapon_event(Player *, s32, s32, s32);
extern s32 hero_take_weapon_message(Player *, s32, s32, FireMessage *);
extern s32 weapon_get_stat_column(s32);
extern s32 weapon_get_level_pal(s32, s32);
extern void omega_mod_unlock(s32, s32, s32, s32);
extern s32 omega_mod_allows_weapon_pal(s32, s32);
extern s32 weapon_get_omega_mod(s32, s32);
extern s32 func_L01_005DC118(s32);
extern s32 hero_weapon_is_usable(Player *, s32);
extern void shock_cannon_get_reach(Player *, Reach *);
extern void shock_cannon_build_damage(Moby *, vu0_q *);
extern void shock_cannon_hit_cone(Moby *, vu0_q *);
extern void func_L01_00408638(Moby *);
extern void shock_cannon_reset_state(Moby *);
extern void shock_cannon_update_aim(Moby *, Player *, vu0_q);
extern void shock_cannon_fire_shot(Moby *, Player *, Reach *, vu0_q *);
extern void shock_cannon_play_release_sound(Moby *);
extern void shock_cannon_update_target(Moby *, Player *);
extern void shock_cannon_queue_target_marker(Moby *, Player *, Reach *);
extern void shock_cannon_muzzle_effects_spawn(Moby *, vu0_q *);
extern void shock_cannon_muzzle_light_draw(void *);
extern void debris_piece_spawn(vu0_q, vu0_q, s32, f32, f32);
extern Moby *spread_shot_spawn(Moby *, s32);

/* Multiplies a vector by a factor. */
static __inline__ void scale(vu0_q *v, f32 factor) {
    *v = vu0_scale_xyz(*v, vu0_float_x(factor));
}

/* The kind of the player or object with an id, 0 for none. */
static __inline__ s32 kind_of(s32 id) {
    Body *body = guber_find_by_id(id);

    if (body != NULL) {
        return body->table->f10(body);
    }
    return 0;
}

/* Ends the effect that the weapon keeps running. */
static __inline__ void stop(ShockCannonVars *vars, s32 owner) {
    if (vars->rumble_handle >= 0) {
        rumble_stop_hero(vars->rumble_handle, owner);
        vars->rumble_handle = -1;
    }
}

/* Whether a use of the weapon was no shot, or a shot with nothing held. */
static __inline__ u8 is_over(s32 use, u8 held) {
    struct { u8 set; } over;

    over.set = 0;
    if (use != 8 || held == 0) {
        over.set = 1;
    }
    return over.set;
}

/* Updates a held weapon: keeps it with its player, shoots it when the player uses it, and queues it for drawing while its
 * flash lasts. */
void shock_cannon_update(Moby *moby) {
    Reach reach;
    union {
        FireMessage shot;
        vu0_q frame[3];
    } room;
    vu0_q frame[3];
    vu0_q position;
    ShockCannonVars *vars = moby->vars;
    Player *player;
    s32 level;

    func_L01_00408638(moby);
    position = moby->position;
    moby_joint_world_position_pal(moby, 0, &position);
    if (moby->state == 0) {
        shock_cannon_reset_state(moby);
        func_00474368(moby, 1, -1);
    }
    player = moby->vars->player;
    if (player == NULL || player->inventory == 0) {
        return;
    }
    if (player->state == 1) {
        player->table->f3C(player, 29, 1, 0, 1);
    }
    level = weapon_get_level_pal(player->inventory, 3);
    if (level >= 0x62) {
        vars->upgrade_stage = 2;
    } else if (level >= 9) {
        vars->upgrade_stage = 1;
    }
    if (D_L01_002206F1 != 0 && player != NULL && player->is_local == 0 && hero_peek_weapon_event(player, 0, 1, 0) == 0 &&
        hero_weapon_is_usable(player, 0) == 0 && moby->state != 2) {
        D_00220648[3] = 1;
        return;
    }
    if (moby->anim_flags & 2) {
        if (multiplayer_match_mode != 1) {
            moby_set_anim_flags(moby, 1, 2, 0, 0.0f);
        } else {
            moby->f48 = 0;
        }
    }
    shock_cannon_get_reach(player, &reach);
    shock_cannon_update_target(moby, player);
    if (player->is_local != 0 && player->health > 0.0f && player->state != 23 && player->state != 24 && player->state != 25 &&
        player->state != 26 && func_L01_005DC118(player->table->f4C(player)) == 0) {
        shock_cannon_queue_target_marker(moby, player, &reach);
    }
    switch (moby->state) {
    case 1: {
        s32 use = hero_take_weapon_message(player, 0, 1, &room.shot);

        if (use == 8) {
            vu0_q place, barrel, up, out;
            Moby *shell;

            match_state.weapon_shot_counts[player->player_index][weapon_get_stat_column(3)]++;
            if (player->is_local == 0) {
                vu0_q xy = vu0_load_pair(room.shot.aim_direction[0], room.shot.aim_direction[1]);
                vu0_q zw = vu0_load_pair(room.shot.aim_direction[2], 0.0f);

                vars->aim_direction = vu0_join(xy, zw);
            }
            shock_cannon_update_aim(moby, player, position);
            shock_cannon_build_damage(moby, frame);
            vars->f45 = 0;
            vars->f44 = 0;
            shell = vars->blast_moby = spread_shot_spawn(moby, vars->upgrade_stage);
            if (shell != NULL && shell->update_function != NULL) {
                shell->update_function(shell);
            }
            if (multiplayer_match_mode == 1 && player->is_local == 0) {
                u8 tens = room.shot.f28 / 10;

                if (tens != 0 && weapon_get_omega_mod(player->inventory, 3) != tens && omega_mod_allows_weapon_pal(3, tens) != 0) {
                    omega_mod_unlock(player->inventory, tens, -1, 3);
                }
            }
            vars->f4C = 0;
            if (room.shot.target_uid != guber_uid_none) {
                vars->f4C = kind_of(room.shot.target_uid);
            }
            sound_play_moby_pal(0, 0, moby);
            vars->f88 = 2;
            vars->f8A = 7;
            vars->f70 = 0.5f;
            vars->f74 = 0.14285715f;
            vars->f78 = rand_angle_pal();
            vars->f7C = rand_angle_pal();
            vars->f80 = 3;
            vars->f84 = 0.33333334f;
            vars->f8C = rand_angle_pal();
            place = moby->position;
            moby_joint_world_position_pal(moby, 0, &place);
            shock_cannon_muzzle_effects_spawn(moby, &place);
            shock_cannon_hit_cone(moby, frame);
            moby_joint_world_position_pal(moby, 2, &barrel);
            up = moby->basis[2];
            scale(&up, rand_range_pal(3.75f, 6.25f) * 0.020000001f);
            out = moby->basis[0];
            scale(&out, rand_range_pal(4.5f, 7.5f) * 0.020000001f);
            debris_piece_spawn(barrel, vu0_add_xyz(up, out), 100, 30.0f, 2.5f);
            func_00474368(moby, 2, -1);
        } else if (use == 4) {
            shock_cannon_play_release_sound(moby);
        }
        if (is_over(use, player->is_firing)) {
            stop(vars, player->f2F00);
        }
        break;
    }
    case 2:
        shock_cannon_update_aim(moby, player, position);
        shock_cannon_build_damage(moby, room.frame);
        player_mobys_restore_collision_except(vars->player->team);
        shock_cannon_fire_shot(moby, player, &reach, room.frame);
        player_mobys_clear_collision();
        break;
    }
    timer_tick_short(&vars->f8A);
    timer_tick_short(&vars->f88);
    timer_tick_pal(&vars->f80);
    if (player != NULL && player->is_local != 0 && (vars->f88 != 0 || vars->f8A != 0)) {
        callback_list_append_pal(&draw_callbacks, shock_cannon_muzzle_light_draw, moby);
    }
}
