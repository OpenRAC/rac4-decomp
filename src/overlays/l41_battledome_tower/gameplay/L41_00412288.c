/* cflags: -mvu0-use-vf0-vf9 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} MobyClass;

typedef struct {
    f32 f0;
    u8 pad4[0xC];
    s32 f10;
} Effect;

typedef struct {
    u8 pad0[0x50];
    Effect f50;
    u8 pad64[0x7C];
    s32 respawn_delay;
    s32 taken_time;
    Moby *model;
    u8 padEC[8];
    s32 fF4;
    u32 taker_id;
} Vars;

struct Moby {
    vu0_q f0;
    vu0_q position;
    u8 state;
    u8 pad21[3];
    MobyClass *f24;
    u8 pad28[4];
    u8 damage_slot;
    u8 pad2D[3];
    u8 f30;
    u8 f31;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x2E];
    u8 f64;
    u8 f65;
    u8 pad66[4];
    u16 state_frames;
    u8 pad6C[0x2C];
    s32 f98;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF[0x21];
    vu0_q fE0;
    u8 padF0[8];
    f32 fF8;
};

typedef struct {
    u8 pad0[0x3C];
    Moby *f3C;
} HitSlot;

typedef struct {
    u8 pad0[0x20];
    s32 f20;
    s32 f24;
    u8 pad28[4];
    f32 damage;
} Hit;

typedef struct {
    s32 id;
    u8 pad4[0x9C];
    vu0_q position;
    u8 padB0[0x25BD];
    u8 active;
    u8 pad266E[0x7B2];
    f32 health;
    u8 pad2E24[0xF0];
    s32 f2F14;
} Player;

typedef struct {
    u8 pad0[0x32];
    u8 f32;
    u8 f33;
    u8 pad34[8];
    s32 f3C;
} Settings;

extern s32 current_level;
extern Settings *match_rules;
extern s32 *hero_count_ptr;
extern s32 D_0021E694;
extern HitSlot D_0023F980[];
extern s32 level_game_time[];

extern s32 func_L41_00411570(Moby *);
extern s32 func_L41_00625378(void);
extern s32 func_L41_00411460(Moby *);
extern s32 func_00546A20(s32);
extern void moby_delete(Moby *);
extern s32 func_L01_006B3D48(Moby *, s32, s32);
extern s32 func_L41_00411C00(Moby *);
extern s32 func_L41_00411A80(s32);
extern void moby_set_class(Moby *, s32);
extern void func_L41_00412A88(Moby *);
extern void func_L00_006A96C0(Moby *, s32);
extern void moby_set_state(Moby *, s32, s32);
extern s32 func_L41_004114B8(Moby *);
extern void func_L41_00412DB8(Moby *);
extern void func_004E1A58(Moby *, s32);
extern s32 func_L41_0061C668(Moby *);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern void func_L41_00413148(Moby *, s32, Hit *);
extern Player *func_00510FB8(s32);
extern s32 pickup_event_pending_open(Moby *);
extern void func_L41_004117A0(Moby *, Player *);
extern s32 func_L41_00411448(Moby *);
extern s32 func_L41_004114C8(Moby *);
extern s32 func_L41_004114A8(Moby *);
extern f32 angle_add(f32, f32);
extern void func_L41_00413530(Moby *);
extern Player *local_hero_get(s32);
extern s32 func_L41_00411C20(Player *, Moby *);
extern void message_request_once(s32, s32, s32);
extern Player *func_00510C58(u32);
extern s32 func_L41_00413000(Moby *, Player *);
extern void func_L41_004114D8(Moby *);

/* Whether this is the first update in the state. */
static __inline__ s32 first_frame(Moby *moby)
{
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ void mark(Effect *effect)
{
    effect->f10 |= 1;
}

/* The hit the item took, if any. */
static __inline__ Hit *get_hit(Moby *moby)
{
    if (moby->damage_slot == 0xFF || (D_0023F980 + moby->damage_slot)->f3C != moby) {
        return 0;
    }
    return moby_damage_get(moby, 0x581801, 0);
}

/* The square of the distance. */
static __inline__ f32 distance2(vu0_q a, vu0_q b)
{
    vu0_q saved[1];
    vu0_q sum;

    sum = vu0_reduce_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones());
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Whether the item has its shown model. */
static __inline__ s32 has_model(Vars *v)
{
    return v->model != 0;
}

/* Hides the item and stops its collision. */
static __inline__ void hide(Moby *moby)
{
    moby->f98 = 0;
    moby->flags |= 0x41;
    moby->flags &= 0xEFFF;
    func_004E1A58(moby, 1);
}

/* Update of an item that players pick up. State 0 sets it up, or removes it where it does not
   belong; 1 waits for a hit; 2 comes back after a while; 3 hides it; 4 turns the shown item
   about its axis and gives it to a player who comes near; 5 gives the item to that player after
   90 frames; 6 waits. */
void func_L41_00412288(Moby *moby)
{
    Vars *vars;

    vars = moby->vars;
    if ((moby->flags & 0x80) && current_level == 4) {
        return;
    }
    mark(&vars->f50);
    switch (moby->state) {
    case 0: {
        s32 i, players, slot, class_id, variable_weapon, bit;

        if (first_frame(moby)) {
            if (func_L41_00411570(moby)) {
                players = func_L41_00625378();
                variable_weapon = func_L41_00411460(moby);
                if (variable_weapon == 0 || (players != 0 && (players != 1 || func_00546A20(2) == 0))) {
                    goto keep;
                }
            }
            moby_delete(moby);
            return;
        keep:
            func_L01_006B3D48(moby, -1, 1);
            vars->respawn_delay = vars->respawn_delay * 1000;
            moby->f30 = 0xFF;
            if (variable_weapon != 0) {
                class_id = 0x1F1E;
                slot = func_L41_00411C00(moby);
                if (func_L41_00625378() == 1) {
                    for (i = 0; i < 20; i++) {
                        if (func_00546A20(i)) {
                            class_id = func_L41_00411A80(i);
                            break;
                        }
                    }
                }
                bit = 1 << slot;
                if ((match_rules->f3C & bit) == 0) {
                    moby_set_class(moby, class_id);
                }
            }
            func_L41_00412A88(moby);
            func_L00_006A96C0(moby, -1);
            moby->fBE &= 0xE7;
            vars->f50.f0 = 0;
            moby->flags &= 0xEFFF;
        }
        if (vars->fF4 != 0) {
            moby_set_state(moby, 1, -1);
            vars->f50.f0 = 1.0f;
            moby->flags |= 0x1000;
            if (func_L41_004114B8(moby)) {
                moby->f64 = 10;
                moby->f65 = 0x20;
                func_L41_00412DB8(moby);
            }
        } else {
            hide(moby);
            moby_set_state(moby, 6, -1);
        }
        break;
    }
    case 1: {
        Hit *hit;
        Player *player;
        s32 by_hero;

        if (func_L41_0061C668(moby) == 0) {
            hit = get_hit(moby);
            if (hit != 0 && hit->f24 == 0x100000) {
                hit = 0;
            }
            moby->damage_slot = 0xFF;
            by_hero = 0;
            player = 0;
            if (hit != 0 && hit->damage > 0.0f) {
                func_L41_00413148(moby, 0, hit);
                moby_set_state(moby, 2, -1);
                if (hit->f20 != 0) {
                    player = func_00510FB8(hit->f20);
                    if (player != 0) {
                        by_hero = player->active != 0;
                    }
                }
            }
            if (by_hero != 0 && pickup_event_pending_open(moby) == 0) {
                func_L41_004117A0(moby, player);
            }
        }
        break;
    }
    case 2:
        if (first_frame(moby)) {
            hide(moby);
        }
        if (++moby->state_frames > 90) {
            moby_set_state(moby, 1, -1);
            moby->flags &= 0xFFBE;
            moby->flags |= moby->f24->f44 & 0x1000;
            moby->f98 = moby->f24->f10;
        }
        break;
    case 3:
        hide(moby);
        moby_set_state(moby, 4, -1);
        moby->damage_slot = 0xFF;
        break;
    case 4: {
        s32 i;

        if (func_L41_00411448(moby) || func_L41_004114C8(moby) || func_L41_004114A8(moby)) {
            if (vars->model != 0) {
                vu0_q axis = moby->fE0;
                vu0_q offset, turn;
                s32 acc;

                vars->model->fF8 = angle_add(vars->model->fF8, 0.07853982f);
                turn = vu0_axis_quat(axis, -0.03926991f);
                offset = vu0_sub_xyz(vars->model->position, vu0_scale_xyz(vars->model->f0, vu0_const_x(0x3A800000)));
                turn = vu0_scale(turn, vu0_root2_x());
                vars->model->position = vu0_add_xyz(moby->position, vu0_spin_acc(offset, turn, acc));
                axis = vu0_resize_acc(axis, 0.75f, acc);
                vars->model->position = vu0_add_xyz(vars->model->position, axis);
            }
        }
        if (vars->model == 0 || vars->model->f31 != 0) {
            func_L41_00413530(moby);
        }
        for (i = 0; i < *hero_count_ptr; i++) {
            Player *player = local_hero_get(i);

            if (player != 0 && distance2(player->position, moby->position) < 4.5f) {
                if (func_L41_00411C20(player, moby) && player->health > 0.0f) {
                    if (has_model(vars)) {
                        vars->model->flags |= 0x41;
                        vars->model->flags &= 0xEFFF;
                        vars->model->f98 = 0;
                        func_004E1A58(vars->model, 1);
                    }
                    vars->taker_id = player->id;
                    moby_set_state(moby, 5, -1);
                    return;
                }
                if (func_L41_004114B8(moby) && D_0021E694 == 1 && match_rules->f32 != 0 && player->f2F14 == D_0021E694 &&
                    match_rules->f33 != 0) {
                    message_request_once(0x2F70, 0x651, 2);
                }
            }
        }
        break;
    }
    case 5:
        if (++moby->state_frames > 90) {
            Player *player = func_00510C58(vars->taker_id);

            if (player != 0 && player->active != 0 && player->health > 0.0f && func_L41_00413000(moby, player)) {
                hide(moby);
                func_L41_004114D8(moby);
                vars->taken_time = level_game_time[0];
                moby_set_state(moby, 6, -1);
            } else {
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    case 6:
        break;
    }
}
