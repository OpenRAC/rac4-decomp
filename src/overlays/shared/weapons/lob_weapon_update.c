#include "common.h"
#include "vu0.h"
#include "pal/object_callback.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct LobWeaponMoby LobWeaponMoby;
typedef struct LobWeaponHero LobWeaponHero;

typedef struct {
    u8 pad0[0x4C];
    s32 (*m4C)(LobWeaponHero *);
} HeroVtable;

struct LobWeaponHero {
    u8 pad0[0x14];
    HeroVtable *vt;
    u8 pad18[0x374];
    s32 f38C;
    u8 pad390[0x260];
    LobWeaponMoby *auto_aim_target;
    u8 pad5F4[0x1FD8];
    s32 state;
    u8 pad25D0[0x8A];
    u8 f265A;
    u8 pad265B[0x12];
    u8 is_local;
    u8 pad266E[0x76];
    void *inventory;
    u8 pad26E8[0x738];
    f32 health;
    u8 pad2E24[0xAA];
    u8 f2ECE;
    u8 pad2ECF;
    u8 f2ED0;
    u8 pad2ED1[0x2F];
    s32 f2F00;
};

typedef struct {
    u8 pad0[0x3C];
    s32 rumble_handle;
    LobWeaponHero *hero;
    LobWeaponMoby *aimed_moby;
    LobWeaponMoby *f48;
} LobWeaponVars;

struct LobWeaponMoby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x34];
    u8 f55;
    u8 pad56[0x56];
    LobWeaponVars *vars;
};

extern u8 D_00220644;
extern u8 lob_weapon_cannot_aim;
extern PalObjectCallbackNode *draw_callbacks;
extern void lob_weapon_draw_landing_marker(u8 *);

extern s32 hero_peek_weapon_event(LobWeaponHero *, s32, s32, s32);
extern s32 hero_weapon_is_usable(LobWeaponHero *, s32);
extern void moby_set_anim_flags(LobWeaponMoby *, s32, s32, s32, f32);
extern f32 *moby_get_damage_vars(LobWeaponMoby *);
extern s32 ui_player_widgets_create_level(s32);
extern void moby_joint_world_position(LobWeaponMoby *, s32, vu0_q *);
extern void weapon_point_keep_above_ground(vu0_q *, LobWeaponHero *);
extern s32 alpha_mod_installed_count(void *, s32, s32);
extern void lob_weapon_find_target(LobWeaponMoby *, LobWeaponHero *, vu0_q);
extern void lob_weapon_solve_throw(LobWeaponMoby *, LobWeaponHero *, vu0_q);
extern void lob_weapon_reset_state(LobWeaponMoby *);
extern void hero_cancel_weapon_action(LobWeaponHero *);
extern s32 hero_take_weapon_message(LobWeaponHero *, s32, s32, u8 *);
extern void lob_weapon_throw_shot(LobWeaponMoby *, LobWeaponHero *, u8 *, vu0_q);
extern void lob_weapon_finish_throw(LobWeaponMoby *, LobWeaponHero *);
extern void rumble_stop_hero(s32, s32);
extern void moby_set_state(LobWeaponMoby *, s32, s32);

/* Returns 1 when there is no player. */
static inline u8 player_missing(LobWeaponHero *player) { if (!player) return 1; return 0; }

/* Updates the thrown weapon in the hero's hand: keeps the throw prediction while the hero can
   throw, handles the fire messages of the weapon slot and queues the landing marker. */
void lob_weapon_update(LobWeaponMoby *moby) {
    u8 message_data[0x50];
    vu0_q muzzle;
    LobWeaponVars *vars = moby->vars;
    LobWeaponHero *hero;
    s32 cannot_aim = 0;
    s32 message;

    u8 enabled = D_00220644;
    hero = vars->hero;
    if (enabled != 0 && hero != NULL && hero->is_local == 0 && hero_peek_weapon_event(hero, 0, 1, 0) == 0 && hero_weapon_is_usable(hero, 0) == 0) {
        cannot_aim = 1;
        lob_weapon_cannot_aim = cannot_aim;
    }

    if (moby->f55 & 2) {
        moby_set_anim_flags(moby, 1, 2, 0, 0.0f);
    }

    vars->aimed_moby = NULL;
    if (hero != NULL && cannot_aim == 0) {
        LobWeaponMoby *aimed_moby = hero->auto_aim_target;
        LobWeaponVars *v = moby->vars;
        if (aimed_moby != NULL) {
            u8 kind = aimed_moby->state;
            if (kind == 0xFE) goto held_check;
            if (kind == 0xFD) goto held_check;
            {
                f32 *health = moby_get_damage_vars(aimed_moby);
                if (health != NULL && *health > 0.0f) {
                    v->aimed_moby = hero->auto_aim_target;
                }
            }
        }
held_check:
        if (hero->is_local != 0 && hero->health > 0.0f &&
            hero->state != 0x17 && hero->state != 0x18 && hero->state != 0x19 && hero->state != 0x1A &&
            ui_player_widgets_create_level(hero->vt->m4C(hero)) == 0) {
            vu0_q *pos = &muzzle;
            struct { u8 value; } make_effect, flag;
            LobWeaponMoby *held;
            moby_joint_world_position(moby, 0, pos);
            make_effect.value = 0;
            weapon_point_keep_above_ground(pos, hero);
            flag.value = 0;
            held = vars->aimed_moby;
            if (hero->state == 1 || hero->state == 0x1D || hero->f2ECE != 0 || hero->f2ED0 != 0) {
                flag.value = 1;
            }
            if (flag.value == 0 && held == NULL && alpha_mod_installed_count(hero->inventory, 7, 3) != 0) {
                make_effect.value = 1;
            }
            if (make_effect.value != 0) {
                lob_weapon_find_target(moby, hero, muzzle);
            }
            lob_weapon_solve_throw(moby, hero, muzzle);
        }
    }

    switch (moby->state) {
    default:
        goto check_draw;
    case 0:
        lob_weapon_reset_state(moby);
        hero = vars->hero;
        break;
    case 1:
        break;
    }

    if ((u8)player_missing(hero) != 0) {
        return;
    }
    if (hero->f38C >= 0x15) {
        hero_cancel_weapon_action(hero);
    }
    if (cannot_aim != 0) {
        return;
    }

    message = hero_take_weapon_message(hero, 0, 1, message_data);
    if (message == 8) {
        LobWeaponMoby *m = vars->f48;
        if (m != NULL && m->state != 0xFE && m->state != 0xFD) goto state4;
        lob_weapon_throw_shot(moby, hero, message_data, muzzle);
        goto end_state;
    }
state4:
    if (message == 4) {
        lob_weapon_finish_throw(moby, hero);
    }
end_state:

    if (message != 8 || hero->f265A == 0) {
        LobWeaponVars *v = moby->vars;
        if (v->rumble_handle >= 0) {
            rumble_stop_hero(v->rumble_handle, hero->f2F00);
            v->rumble_handle = -1;
        }
    }
    moby_set_state(moby, 1, -1);

check_draw:
    if (hero->is_local != 0) {
        callback_list_append(&draw_callbacks, (PalObjectCallback)lob_weapon_draw_landing_marker, moby);
    }
}
