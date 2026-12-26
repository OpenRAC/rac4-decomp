/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Player Player;

/* A vector that is always in memory. */
typedef struct { vu0_q v; } Point;

typedef struct {
    u8 pad00[0x3C];
    void (*f3C)(Player *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*f4C)(Player *);
} Methods;

typedef struct {
    u8 pad00[0x10];
    s32 collision;
    u8 pad14[0x24 - 0x14];
    f32 scale;
} Class;

typedef struct AimedMountVars AimedMountVars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Class *class_data;
    u8 pad28[0x30 - 0x28];
    u8 f30;
    u8 pad31;
    u16 f32_;
    u16 flags;
    u8 pad36[0x70 - 0x36];
    f32 scale;
    u16 f74;
    u8 pad76[0x98 - 0x76];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    AimedMountVars *vars;
    u8 padB0[0xB8 - 0xB0];
    struct Moby *parent;
    s16 class_id;
    u8 fBE;
    u8 padBF[0xE0 - 0xBF];
    vu0_q up_direction;
} Moby;

struct Player {
    u8 pad0000[0x14];
    Methods *methods;
    u8 pad0018[0x39C - 0x18];
    s16 f39C;
    u8 pad039E[0x1848 - 0x39E];
    Moby *gun_target;
    u8 pad184C[0x19FC - 0x184C];
    Moby *lock_target;
    u8 pad1A00[0x1A20 - 0x1A00];
    f32 lock_progress;
    u8 pad1A24[0x1A80 - 0x1A24];
    vu0_q aim_point;
    u8 pad1A90[0x25CC - 0x1A90];
    s32 state;
    u8 pad25D0[0x266D - 0x25D0];
    u8 is_local;
    u8 pad266E[0x2E20 - 0x266E];
    f32 health;
    u8 pad2E24[0x2EF0 - 0x2E24];
    Moby *moby;
    u8 pad2EF4[0x2EFC - 0x2EF4];
    vu0_q *view_camera;
};

struct AimedMountVars {
    Player *player;
    s32 f4;
    Moby *target;
    s16 fC;
    u8 fE;
    u8 fF;
    f32 f10;
    s32 f14;
    s32 loop_sound_handle;
    Moby *beam_moby;
};

typedef struct {
    u8 pad00[0x14];
    f32 f14;
} Body;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad08[0x13 - 8];
    u8 f13;
} Record;

extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern Moby *moby_spawn_pal(s32, s32);
extern void moby_delete_pal(Moby *);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern void func_00474368(Moby *, s32, s32);
extern f32 func_00476080(f32 *, f32, f32);
extern Record *moby_get_motion_vars_pal(Moby *);
extern Record *moby_get_reaction_vars(Moby *);
extern Body *moby_get_damage_vars_pal(Moby *);
extern void sound_stop_by_index(s32, Moby *);
extern s32 sound_play_class_at(s32, s32, Moby *, vu0_q *, s32);
extern Player *mp_player_from_moby(Moby *);
extern void hero_find_moby_owner(Moby *, AimedMountVars *);
extern void hero_equip_item_mobys(Player *, s32);
extern void hero_cancel_weapon_action(Player *);
extern s32 hero_take_weapon_message(Player *, s32, s32, u8 *);
extern s32 ui_player_widgets_create_level(s32);
extern s32 hero_weapon_is_usable(Player *, s32);
extern void aimed_mount_release_target(Moby *);
extern s32 moby_target_in_flat_range(Moby *, Moby *);
extern vu0_q moby_cover_sphere_get_pal(Moby *);
extern void aimed_mount_charge_sparks_draw(Moby *, Moby *);
extern void target_shell_draw(Moby *);
extern void target_pick_near_point(Moby *, Moby *, vu0_q *, vu0_q *);
extern void target_marker_add(s32, Moby *, s32, f32, vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

extern s32 D_0021E8A4__pal;
extern u8 D_00222B9C__pal[4];
extern Player *D_003660F8__pal[];
s32 D_00221A30 = 0;

/* v / whole, kept as a division. */
static __inline__ f32 part_of(f32 v, f32 whole) {
    return v / whole;
}

/* How far point is from the player's first position, as a share of 150. */
static __inline__ f32 range_share(Player *player, const vu0_q *point) {
    vu0_q saved[2];

    return part_of(vu0_read_x(vu0_sqrt(vu0_reduce_xyz(vu0_square(vu0_sub_xyz(*player->view_camera, *point)), vu0_ones()), saved)), 150.0f);
}

/* The square of the distance from b to a on the ground plane. */
static __inline__ f32 distance_squared(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b)));
    return vu0_read_x(sum[0]);
}

/* Keeps a value between two others. */
static __inline__ f32 clamp(f32 v, f32 low, f32 high) {
    v = v > high ? high : v;
    return v < low ? low : v;
}

/* What the player's weapon button does. */
static __inline__ s32 held_button(Player *player) {
    u8 state[0x50];

    return hero_take_weapon_message(player, 0, 1, state);
}

/* Whether the player aims with this weapon: alive, in none of four states and not busy. */
#define CAN_AIM(p) ((p)->health > 0.0f && (p)->state != 0x17 && (p)->state != 0x18 && (p)->state != 0x19 && \
                    (p)->state != 0x1A && (p)->is_local != 0 && func_L00_006263E8((p)->methods->f4C(p)) == 0)

/* Marks a point for the player in a colour. */
static __inline__ void aim_at(Player *player, Moby *moby, s32 color, f32 share, vu0_q *point, s32 kind) {
    if (player->is_local != 0)
        target_marker_add(player->methods->f4C(player), moby, color, share, point, kind, -1, 4, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
}

/* Gives the position of one part of a moby. */
static __inline__ void part_position(Moby *moby, s32 part, vu0_q *out) {
    Moby *owner;

    /* FAKEMATCH: no code. The branches that skip the aim marker have empty delay slots on the disc although `move $a0, $s2` stands at their
     * target. reorg.c takes that move for the slot, because $a0 is dead on the other side; only an asm in front of it ends its search. */
    __asm__("");
    owner = moby;
    /* FAKEMATCH: no code. Behind the asm above the move to $a0 and gcse's copy of &point ($s5) are ready in the same cycle with the same priority
     * in sched2, and the copy goes first by its place. One more insn that waits for $a0 puts the move in front, as on the disc. */
    __asm__("" : "=r"(owner) : "0"(owner));
    moby_joint_world_position_pal(owner, part, out);
}

/* Updates a mount that its player aims: finds the target ahead, marks it for the player and links to it with a beam. */
void aimed_mount_update(Moby *moby) {
    AimedMountVars *vars = moby->vars;
    Player *player;
    vu0_q point;
    vu0_q spot;
    Point dir;

    if (vars->player != 0 && vars->player->state == 1)
        vars->player->methods->f3C(vars->player, 0x1D, 1, 0, 1);
    switch (moby->state) {
    case 0:
        moby->f30 = 0xFF;
        hero_find_moby_owner(moby, vars);
        moby->fBE &= 0xFB;
        moby->flags |= 8;
        vars->fC = -1;
        vars->f10 = 0.0f;
        vars->f14 = -1;
        vars->loop_sound_handle = -1;
        if (vars->player != 0)
            moby->f74 |= 2;
        else if (vars->f4 != 0)
            moby->f74 |= 1;
        func_00474368(moby, 1, -1);
        break;
    case 1:
        player = vars->player;
        if (player != 0) {
            f32 reach;
            f32 charge;
            Moby *target;
            s32 held;

            if (CAN_AIM(player))
                aim_at(player, moby, 0x800FF000, 0.7f, 0, 0x56);
            part_position(moby, 0, &point);
            reach = 8.0f;
            if (D_0021E8A4__pal != 1)
                reach = 14.0f;
            dir.v = vu0_resize_copy(vu0_sub_xyz(player->aim_point, point), reach);
            target = 0;
            charge = clamp(part_of(player->lock_progress - 0.45f, 0.55f), 0.0f, 1.0f);
            if (charge != 0.0f) {
                if (player->lock_target != 0 && moby_target_in_flat_range(moby, player->lock_target) && distance_squared(player->lock_target->position, point) < 196.0f) {
                    f32 share;
                    Body *body;

                    target = player->lock_target;
                    share = range_share(vars->player, &target->position);
                    spot = target->position;
                    body = moby_get_damage_vars_pal(target);
                    if (body != 0)
                        spot = vu0_add_xyz(spot, vu0_scale_xyz(target->up_direction, vu0_load_x(body->f14)));
                    if (player->is_local != 0 && player->health > 0.0f && player->state != 0x17 && player->state != 0x18 && player->state != 0x19 &&
                        player->state != 0x1A && ui_player_widgets_create_level(player->methods->f4C(player)) == 0) {
                        aim_at(player, moby, 0xFF00FFFF, fabs_asm(0.9f - share * 0.65f), &spot, 0x26);
                    }
                    vars->player->gun_target = target;
                }
            }
            target_pick_near_point(moby, target, &point, &dir.v);
            held = held_button(player);
            if (moby_target_in_flat_range(moby, vars->target) && (hero_weapon_is_usable(player, 0) || held == 8 || held == 4)) {
                if (vars->fE == 0) {
                    hero_equip_item_mobys(player, -1);
                    vars->fE = 1;
                }
                aimed_mount_charge_sparks_draw(moby, vars->target);
            } else {
                if (vars->fE != 0) {
                    hero_cancel_weapon_action(player);
                    vars->fE = 0;
                }
                aimed_mount_release_target(moby);
            }
        } else if ((moby->fBE & 4) && vars->target != 0) {
            if (moby_target_in_flat_range(moby, vars->target))
                aimed_mount_charge_sparks_draw(moby, vars->target);
        } else {
            aimed_mount_release_target(moby);
        }
        break;
    }
    if (vars->fF != 0) {
        vu0_q place;

        func_00476080(&vars->f10, 1.0f, 0.41666666f);
        callback_list_append_pal(D_00222B9C__pal, target_shell_draw, moby);
        place = moby_cover_sphere_get_pal(vars->target);
        if (vars->beam_moby == 0 || vars->beam_moby->state == 0xFE || vars->beam_moby->state == 0xFD) {
            vars->beam_moby = moby_spawn_pal(0x2748, 0);
            vars->beam_moby->parent = moby;
            vars->beam_moby->f30 = 0xFF;
            vars->beam_moby->f32_ = 0xFF;
            D_00221A30 = (s32)vars->beam_moby;
        }
        if (vars->beam_moby != 0) {
            vars->beam_moby->scale = vars->beam_moby->class_data->scale * vec_w(place);
            vars->beam_moby->position = place;
            vars->beam_moby->state = 8;
            if (vars->target != 0 && vars->target->class_id == 0x268B) {
                if (moby_get_motion_vars_pal(vars->target)->f4 & 4)
                    vars->beam_moby->collision = vars->beam_moby->class_data->collision;
                else
                    vars->beam_moby->collision = 0;
            }
        }
    } else if (vars->f10 > 0.0f) {
        if (vars->target == 0) {
            vars->f10 = 0.0f;
        } else if (vars->target->flags & 1) {
            vars->f10 = 0.0f;
        } else {
            func_00476080(&vars->f10, 0.0f, 0.35833335f);
            if (vars->f10 > 0.0f)
                callback_list_append_pal(D_00222B9C__pal, target_shell_draw, moby);
        }
    }
    if (vars->fF == 0 && vars->beam_moby != 0) {
        moby_delete_pal(vars->beam_moby);
        vars->beam_moby = 0;
        D_00221A30 = 0;
    }
    if (vars->f10 != 0.0f && vars->target != 0) {
        if (vars->target->class_id == 0x268B) {
            Record *record = moby_get_reaction_vars(vars->target);

            if (record != 0)
                record->f13 = 2;
        } else {
            Player *other = mp_player_from_moby(vars->target);

            if (other == 0) {
                s32 i;

                other = D_003660F8__pal[0];
                for (i = 0; i < 10; other = D_003660F8__pal[++i]) {
                    if (other != 0 && other->moby == vars->target)
                        break;
                }
            }
            if (other != 0)
                other->f39C = 2;
        }
        if (vars->loop_sound_handle == -1)
            vars->loop_sound_handle = sound_play_class_at(1, 4, moby, &vars->target->position, 0x260A);
    } else {
        sound_stop_by_index(1, moby);
    }
}
