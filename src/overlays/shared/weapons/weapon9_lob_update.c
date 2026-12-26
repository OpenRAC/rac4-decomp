/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef struct PalObjectCallbackNode PalObjectCallbackNode;
typedef void (*PalObjectCallback)(void *object);
void callback_list_append(PalObjectCallbackNode **head, PalObjectCallback callback, void *object);
typedef struct Moby40B498 Moby40B498;
typedef struct Player40B498 Player40B498;
typedef struct {
    u8 pad0[0x4C];
    s32 (*m4C)(Player40B498 *);
} PlayerVt40B498;
struct Player40B498 {
    u8 pad0[0x14];
    PlayerVt40B498 *vt;
    u8 pad18[8];
    vu0_q f20;
    u8 pad30[0x70];
    vu0_q fA0;
    u8 padB0[0x2DC];
    s32 f38C;
    u8 pad390[0x260];
    Moby40B498 *f5F0;
    u8 pad5F4[0x1FD8];
    s32 f25CC;
    u8 pad25D0[0x8A];
    u8 f265A;
    u8 pad265B[0x12];
    u8 f266D;
    u8 pad266E[0x76];
    void *f26E4;
    u8 pad26E8[0x738];
    f32 f2E20;
    u8 pad2E24[0xAA];
    u8 f2ECE;
    u8 pad2ECF;
    u8 f2ED0;
    u8 pad2ED1[0x2F];
    s32 f2F00;
};
typedef struct {
    u8 pad0[0x38];
    s32 rumble_handle;
    u8 pad3C[4];
    Player40B498 *owner;
    Moby40B498 *f44;
    u8 pad48[6];
    u8 aim_blocked;
} LobWeaponVars;
struct Moby40B498 {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x34];
    u8 f55;
    u8 pad56[0x56];
    LobWeaponVars *fAC;
};
extern PalObjectCallbackNode *draw_callbacks;
extern void weapon9_lob_draw_callback(u8 *);
extern void moby_set_anim_flags(Moby40B498 *, s32, s32, s32, f32);
extern f32 *moby_get_damage_vars(Moby40B498 *);
extern s32 ui_player_widgets_create_level(s32);
extern s32 hero_aim_is_blocked(vu0_q, vu0_q, void *, void *);
extern void moby_joint_world_position(Moby40B498 *, s32, vu0_q *);
extern void weapon9_lob_predict_arc(Moby40B498 *, Player40B498 *, vu0_q);
extern void weapon9_lob_init(Moby40B498 *);
extern void hero_cancel_weapon_action(Player40B498 *);
extern s32 hero_take_weapon_message(Player40B498 *, s32, s32, u8 *);
extern void weapon9_lob_fire(Moby40B498 *, Player40B498 *, u8 *, vu0_q);
extern void weapon9_lob_finish_throw(Moby40B498 *, Player40B498 *);
extern void rumble_stop_hero(s32, s32);
extern void moby_set_state(Moby40B498 *, s32, s32);
/* Whether a is less than b. */
static __inline__ s32 below(f32 a, f32 b) {
    s32 r = 1;
    if (!(a < b))
        r = 0;
    return (u8)r;
}
/* Whether there is no player. */
static inline u8 player_missing(Player40B498 *player) { if (!player) return 1; return 0; }

/* Updates a held object: its owner, where it sits and the effect it plays. */
void weapon9_lob_update(Moby40B498 *moby) {
    u8 shot[0x50];
    vu0_q muzzle;
    LobWeaponVars *vars = moby->fAC;
    Player40B498 *hero;
    s32 message;

    hero = vars->owner;
    if (moby->f55 & 2) {
        moby_set_anim_flags(moby, 1, 2, 0, 0.0f);
    }

    vars->f44 = NULL;
    if (hero != NULL) {
        Moby40B498 *a0 = hero->f5F0;
        LobWeaponVars *v = moby->fAC;
        if (a0 != NULL) {
            u8 kind = a0->f20;
            if (kind == 0xFE) goto held_check;
            if (kind == 0xFD) goto held_check;
            {
                f32 *health = moby_get_damage_vars(a0);
                if (health != NULL && *health > 0.0f) {
                    v->f44 = hero->f5F0;
                }
            }
        }
held_check:
        vars->aim_blocked = hero_aim_is_blocked(muzzle, vars->owner->f20, moby, vars->owner);
        if (hero->f266D != 0 && hero->f2E20 > 0.0f &&
            hero->f25CC != 0x17 && hero->f25CC != 0x18 && hero->f25CC != 0x19 && hero->f25CC != 0x1A &&
            ui_player_widgets_create_level(hero->vt->m4C(hero)) == 0) {
            f32 height;
            moby_joint_world_position(moby, 0, &muzzle);
            height = vu0_lane_z(hero->fA0) + 0.2f;
            if (below(vec_z(muzzle), height)) {
                muzzle = vu0_set_z(muzzle, vu0_float_x(height));
            }
            if (vars->aim_blocked == 0) {
                weapon9_lob_predict_arc(moby, hero, muzzle);
            }
        }
    }

    switch (moby->f20) {
    default:
        goto check_draw;
    case 0:
        weapon9_lob_init(moby);
        hero = vars->owner;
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

    message = hero_take_weapon_message(hero, 0, 1, shot);
    if (message == 8) {
        weapon9_lob_fire(moby, hero, shot, muzzle);
    } else if (message == 4) {
        weapon9_lob_finish_throw(moby, hero);
    }

    if (message != 8 || hero->f265A == 0) {
        LobWeaponVars *v = moby->fAC;
        if (v->rumble_handle >= 0) {
            rumble_stop_hero(v->rumble_handle, hero->f2F00);
            v->rumble_handle = -1;
        }
    }
    moby_set_state(moby, 1, -1);

check_draw:
    if (hero->f266D != 0) {
        callback_list_append(&draw_callbacks, (PalObjectCallback)weapon9_lob_draw_callback, moby);
    }
}
