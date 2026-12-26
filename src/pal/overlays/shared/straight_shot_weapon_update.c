/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x3C];
    s32 (*f3C)(Hero *, s32, s32, s32, s32);
} Table;

struct Hero {
    u8 pad0[0x14];
    Table *ops;
    u8 pad18[0x38C - 0x18];
    s32 heldTime;
    u8 pad390[0x3BA - 0x390];
    s16 input_lock_timer;
    u8 pad3BC[0x22F8 - 0x3BC];
    u8 f22F8;
    u8 pad22F9[0x2310 - 0x22F9];
    s32 f2310;
    u8 pad2314[0x25CC - 0x2314];
    s32 state;
    u8 pad25D0[0x265A - 0x25D0];
    u8 is_firing;
    u8 pad265B[0x266D - 0x265B];
    u8 is_local;
    u8 pad266E[0x2F00 - 0x266E];
    void *f2F00;
};

typedef struct {
    vu0_q muzzle;
    u8 pad10[0x30];
    s16 wait;
    s16 shots;
    s32 rumble;
    Hero *hero;
    u8 pad4C[0x56 - 0x4C];
    s16 ready;
    u8 pad58[4];
    s32 idle;
    u8 pad60[4];
    Moby *shot;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 pad31[0x48 - 0x31];
    s32 f48;
    u8 pad4C[0x54 - 0x4C];
    u8 anim_id;
    u8 anim_flags;
    u8 pad56[0x67 - 0x56];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
};

extern vu0_q straight_shot_muzzle_offset; /* 0.25, -0.7, -0.05, 1 */
vu0_q *straight_shot_muzzle_offset_pointer = &straight_shot_muzzle_offset;

extern u8 D_L01_002206F0;
extern u8 D_00220648[4];
extern s32 multiplayer_match_mode;

extern void rumble_stop_hero(s32, void *);
extern void moby_set_anim_flags(Moby *, s32, s32, s32, f32);
extern void func_00474368(Moby *, s32, s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void hero_find_moby_owner(Moby *, Hero **);
extern void hero_cancel_weapon_action(Hero *);
extern void hero_queue_slot_sound_event(Hero *, u8, s32, s16, s32, void *);
extern s32 hero_peek_weapon_event(Hero *, s32, s32, s32);
extern s32 hero_take_weapon_message(Hero *, s32, s32, u8 *);
extern s32 hero_weapon_is_usable(Hero *, s32);
extern void straight_shot_weapon_fire(Moby *, Hero *, u8 *);
extern void hero_gun_aim_update(Moby *, Hero *);
extern s32 rumble_is_playing_for_hero(s32, void *);

/* Updates a gun that a hero holds: aims it, counts and fires its shots, and runs its sounds and the pad's rumble. */
void straight_shot_weapon_update(Moby *moby) {
    u8 event[0x50];
    Vars *vars = moby->vars;
    Hero *hero;
    s32 kind;

    if (moby->state == 0) {
        moby->f30 = 0xFF;
        vars->shots = 0;
        vars->rumble = -1;
        hero_find_moby_owner(moby, &vars->hero);
        vars->ready = 1;
        func_00474368(moby, 1, -1);
    }
    hero = vars->hero;
    if (hero->state == 1) {
        hero->ops->f3C(hero, 0x1D, 1, 0, 1);
    }
    if (D_L01_002206F0 != 0 && hero != 0 && hero->is_local == 0 && hero_peek_weapon_event(hero, 0, 1, 0) == 0
        && hero_weapon_is_usable(hero, 0) == 0) {
        D_00220648[3] = 1;
        return;
    }
    if (moby->anim_flags & 2) {
        if (moby->anim_id != 1) {
            moby_set_anim_flags(moby, 1, 2, 0, 0.0f);
        } else if (multiplayer_match_mode == 1) {
            moby->f48 = 0;
        }
    }
    vars->muzzle = vu0_add_xyz(vu0_turn(*straight_shot_muzzle_offset_pointer, moby->basis), moby->position);
    hero_gun_aim_update(moby, hero);
    if (moby->f67 == 1) {
        kind = hero_take_weapon_message(hero, 0, 1, event);
    }
    if (moby->f67 != 0 && (((hero_weapon_is_usable(hero, 0) != 0 || hero->input_lock_timer != 0) && hero->f2310 >= 0x13)
        || kind == 8 || kind == 4)) {
        vars->shots++;
        vars->wait = 0x11;
        vars->idle = 0;
        if (kind == 8) {
            straight_shot_weapon_fire(moby, hero, event);
            moby->f67 = 0;
            vars->shot->f67 = 1;
        } else if (kind == 4 && vars->ready == 1) {
            sound_play_moby_pal(4, 0, moby);
            vars->ready = 0;
        }
    } else {
        if (hero->input_lock_timer != 0 && hero->f22F8 == 1) {
            hero->f22F8 = 0;
            hero_queue_slot_sound_event(hero, 2, -1, -1, 0, 0);
        }
        if (hero_weapon_is_usable(hero, 0) == 0 || hero->heldTime == 0) {
            vars->idle++;
        }
        if (hero->heldTime >= 0xD && vars->idle >= 8) {
            hero_cancel_weapon_action(hero);
        }
        if (vars->idle >= 0x12) {
            vars->ready = 1;
        }
        if (vars->wait <= 0) {
            vars->shots = 0;
        }
    }
    if (kind != 8 || hero->is_firing == 0) {
        if (vars->rumble >= 0) {
            rumble_stop_hero(vars->rumble, hero->f2F00);
            vars->rumble = -1;
        }
    }
    if (vars->rumble > 0 && rumble_is_playing_for_hero(vars->rumble - 1, hero->f2F00) == 0) {
        vars->rumble = -1;
    }
}
