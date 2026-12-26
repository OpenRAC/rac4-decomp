#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Hero Hero;

typedef struct Methods {
    u8 pad0[0x3C];
    void (*set_state)(Hero *, s32, s32, s32, s32);
} Methods;

typedef struct Moby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x33];
    u8 anim_id;
} Moby;

typedef struct Pad {
    u8 pad0[0x1A0];
    union {
        s32 held;
        u64 both;
    } u;
} Pad;

typedef struct HeroPad {
    u8 pad0[0x1A4];
    s32 pressed_buttons;
} HeroPad;

struct Hero {
    u8 pad0[0x14];
    Methods *methods;
    u8 pad18[0xD8];
    vu0_q fF0;
    u8 pad100[0x1CC];
    f32 ground_distance;
    u8 pad2D0[0x20];
    s32 f2F0;
    u8 pad2F4[4];
    s16 f2F8;
    u8 pad2FA[4];
    s16 airborne_frames;
    u8 pad300[0x70];
    s32 state_frames;
    u8 pad374[0x46];
    s16 input_lock_timer;
    u8 pad3BC[6];
    s16 swing_cooldown;
    u8 pad3C4[0xC];
    u64 f3D0;
    u8 pad3D8[0x60];
    u8 f438;
    u8 pad439[0x73];
    s32 rail_found;
    u8 pad4B0[0x19C];
    s32 f64C;
    u8 pad650[8];
    f32 anim_frame;
    u8 pad65C[0xF4];
    vu0_q f750;
    u8 pad760[0x10EC];
    s16 attack_index;
    u8 pad184E[0x292];
    s32 view_mode;
    u8 pad1AE4[0x228];
    u8 jump_landed_frames;
    u8 pad1D0D;
    u8 jump_falling;
    u8 pad1D0F[0x35];
    s32 flip_direction;
    u8 pad1D48[0x160];
    s32 grapple_target_found;
    u8 pad1EAC[0x18];
    f32 pull_target_score;
    u8 pad1EC8[0x10];
    f32 swing_target_score;
    u8 pad1EDC[2];
    u8 swing_target_found;
    u8 pad1EDF[0x35];
    s32 gadget_target_found;
    u8 pad1F18[0x3D8];
    Moby *weapon_moby;
    u8 pad22F4[0xC];
    s32 attack_button;
    u8 pad2304[6];
    u8 weapon_busy;
    u8 pad230B[5];
    s32 f2310;
    s32 weapon_equip_state;
    s32 held_item;
    u8 pad231C[0x1B4];
    vu0_q f24D0;
    u8 pad24E0[0xE4];
    f32 time_scale;
    u8 pad25C8[4];
    s32 state;
    u8 pad25D0[4];
    s32 state_type;
    u8 pad25D8[0x80];
    u8 f2658;
    u8 pad2659;
    u8 is_firing;
    u8 pad265B[9];
    u8 item_switch_blocked;
    u8 f2665;
    u8 pad2666[0x7E];
    u8 *inventory;
    u8 pad26E8[0x6EC];
    s32 fire_anim_id;
    u8 pad2DD8[0x78];
    s16 dash_tap_window;
    s16 dash_button_frames;
    s16 dash_cooldown;
    u8 pad2E56[0x78];
    u8 crouch_throwing;
    u8 wrench_line_blocked;
    u8 crouch_kept;
    u8 pad2ED1[0x17];
    s32 carried_moby;
    u8 pad2EEC[4];
    Moby *moby;
    u8 pad2EF4[0xC];
    Pad *pad;
    u8 pad2F04[0xC];
    s32 player_index;
    u8 pad2F14[0xB4];
    u8 f2FC8;
};

typedef struct Attack {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x18];
} Attack;

typedef struct Options {
    u8 pad0[0xA8];
    u8 fA8[8];
} Options;

extern s32 pad_pressed_within(s32, s32, s32 *, Pad *);
extern s32 pad_button_remap_for_player(s32, s32);
extern s32 func_0051ADF0(Hero *, Moby *);
extern void hero_restore_current_weapon(Hero *, s32);
extern void hero_set_anim(Hero *, s32, s32, f32, s32);
extern s32 pad_buttons_latest(Pad *);
extern s32 weapon_has_ammo(u8 *, s32);
extern void hero_try_fire_or_click(Hero *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 hero_get_weapon_anim(Hero *, s32);
extern s32 hero_peek_weapon_event(Hero *, s32, s32, s32);
extern void hero_equip_item_mobys(Hero *, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern s32 weapon_is_owned(u8 *, s32);
extern s32 timer_tick_short(s16 *);

extern Options game_settings;
extern Attack hero_attack_timings[];
extern s32 is_online_game;

/* Calls the hero's state-change method for state with its usual flags. */
static inline void change_state(Hero *hero, s32 state)
{
    hero->methods->set_state(hero, state, 1, 0, 1);
}

/* Whether the hero stands still, or as good as. */
static inline s32 standing(Hero *hero)
{
    s32 result = 0;

    if (hero->state == 1 || hero->state == 0x1D || hero->crouch_throwing != 0 || hero->crouch_kept != 0) {
        result = 1;
    }
    return result;
}

/* Checks the attack button against the held item and starts the matching attack state or throw. Returns 1 when
   the state timer dropped, which means that a new state began. */
s32 hero_check_attack_input(Hero *hero)
{
    s32 press_age;
    s32 press_age_item_15;
    s32 held_item;
    s32 button;
    s32 previous_state_frames;
    f32 zero;

    if (hero->item_switch_blocked != 0 && (hero->held_item != 1 || hero->f2F8 != 1)) return 0;
    if (hero->weapon_moby == 0) return 0;
    if (hero->weapon_busy != 0 || hero->weapon_equip_state != 2) return 0;
    held_item = hero->held_item;
    button = hero->attack_button;
    if (game_settings.fA8[hero->player_index] != 0 && (button & 0x20)) {
        button |= 8;
    }
    previous_state_frames = hero->state_frames;
    switch (held_item) {
    case 1: {
        Attack *attack;
        s32 z, window, clamped;

        if (hero->f438 != 0) break;
        if (hero->input_lock_timer != 0) break;
        if ((u32)hero->state_type < 2 || (hero->state_type == 4 && hero->jump_landed_frames != 0)) {
            Moby *weapon;

            if (pad_pressed_within(button, 10, &press_age, hero->pad) == 0) break;
            if (hero->input_lock_timer != 0) break;
            if (hero->pad->u.held & pad_button_remap_for_player(0x10, 0)) break;
            weapon = hero->weapon_moby;
            if (weapon == 0) break;
            if (func_0051ADF0(hero, weapon) == 0) break;
            if (weapon->state != 0) break;
            if (hero->crouch_throwing != 0) break;
            pad_button_remap_for_player(8, hero->player_index);
            if ((game_settings.fA8[hero->player_index] == 1 && (hero->pad->u.held & 1))
                || (game_settings.fA8[hero->player_index] == 0 && (hero->pad->u.both & 0xC))
                || (game_settings.fA8[hero->player_index] == 2 && (hero->pad->u.held & 1))) {
                s32 thrown = 0;

                if ((u8)standing(hero) && (hero->state_frames >= 0x15 || hero->view_mode == 1)) {
                    thrown = 1;
                }
                if (thrown == 0) {
                    if (hero->carried_moby != 0) {
                        hero_restore_current_weapon(hero, 0);
                    } else if (game_settings.fA8[hero->player_index] != 2 || (hero->pad->u.held & 1)) {
                        change_state(hero, 0x15);
                    }
                } else {
                    hero_set_anim(hero, 0x2D, 0, 3.0f, 0);
                }
                hero->crouch_throwing = thrown;
                break;
            }
            if (hero->rail_found != 0) break;
            change_state(hero, 0x13);
            break;
        }
        if ((hero->state == 7 || hero->state == 9 || hero->state == 0xF || hero->state == 0xA || hero->state == 0xD
             || hero->state == 8 || hero->state == 6 || (hero->state == 0xE && 16.0f < hero->anim_frame)
             || (hero->state == 0xB && hero->flip_direction != -1 && 18.0f < hero->anim_frame) || (hero->state == 0xB && hero->flip_direction == -1 && 20.0f < hero->anim_frame)
             || hero->state == 0x2C || hero->state == 0x11)
            && hero->state_frames >= 0xB) {
            s32 frames = 0xE;
            if (hero->state == 0xB || hero->state == 0xE) {
                frames = 0x12;
            }
            if (pad_pressed_within(button, frames, 0, hero->pad) == 0) break;
            if (hero->pad->u.held & 2) break;
            if ((hero->jump_falling == 0 ? 0.1f < hero->ground_distance : 0.57f < hero->ground_distance) || (hero->state == 8 && 0.57f < hero->ground_distance)) {
                change_state(hero, 0x14);
            } else {
                if (hero->rail_found != 0) break;
                change_state(hero, 0x13);
            }
            break;
        }
        if (hero->state_type != 6) break;
        attack = &hero_attack_timings[hero->attack_index];
        if (hero->state == 0x15 && hero->state_frames >= 0x1F && hero->weapon_busy == 0) {
            if (hero->f64C != 0) break;
            if ((f32)attack->f10 <= hero->anim_frame) {
                pad_button_remap_for_player(8, hero->player_index);
            }
        }
        if (hero->f64C != 0) break;
        if ((z = hero->weapon_busy) != 0) break;
        if (!((f32)attack->f10 <= hero->anim_frame)) break;
        window = ((s32)hero->anim_frame - attack->fC) * 2;
        clamped = 1;
        if (window > z) clamped = window;
        if (clamped > 0xF) clamped = 0xF;
        if (pad_pressed_within(button, clamped, 0, hero->pad) == 0) break;
        if (hero->pad->u.held & 2) break;
        pad_button_remap_for_player(8, hero->player_index);
        if (hero->rail_found != 0) break;
        change_state(hero, 0x13);
        break;
    }
    case 0xF: {
        Attack *attack;
        s32 z, window, clamped;

        if (hero->f438 != 0) break;
        if (hero->input_lock_timer != 0) break;
        if ((pad_buttons_latest(hero->pad) & hero->attack_button) == 0) {
            hero->f2FC8 = 0;
        }
        if (hero->state_type == 0 || hero->state_type == 0x1C || hero->state_type == 1 || (hero->state_type == 4 && hero->jump_landed_frames != 0)) {
            s32 frames = 10;
            if (hero->held_item != 0xF) frames = 1;
            if (hero->f2310 < 0x11) break;
            if (pad_pressed_within(button, frames, &press_age_item_15, hero->pad) == 0) break;
            if (hero->input_lock_timer != 0) break;
            hero_try_fire_or_click(hero);
            break;
        }
        if ((hero->state == 7 || hero->state == 9 || hero->state == 0xF || hero->state == 0xA || hero->state == 0xD
             || hero->state == 8 || hero->state == 6 || (hero->state == 0xE && 16.0f < hero->anim_frame)
             || (hero->state == 0xB && hero->flip_direction != -1 && 18.0f < hero->anim_frame) || (hero->state == 0xB && hero->flip_direction == -1 && 20.0f < hero->anim_frame)
             || hero->state == 0x2C || hero->state == 0x11)
            && hero->state_frames >= 0xB) {
            s32 frames = 0xE;
            if (hero->state == 0xB || hero->state == 0xE) {
                frames = 0x12;
            }
            if (hero->held_item != 0xF) frames = 1;
            if (pad_pressed_within(button, frames, 0, hero->pad) == 0) break;
            if (weapon_has_ammo(hero->inventory, hero->held_item) != 0) {
                if ((hero->jump_falling == 0 ? 0.1f < hero->ground_distance : 0.57f < hero->ground_distance) || (hero->state == 8 && 0.57f < hero->ground_distance)) {
                    change_state(hero, 0x14);
                    break;
                }
            }
            hero_try_fire_or_click(hero);
            break;
        }
        if (hero->state_type != 6) break;
        attack = &hero_attack_timings[hero->attack_index];
        if (hero->moby->anim_id == 0x32) {
            if (hero->weapon_busy != 0) break;
            if (hero->pad->u.held & button) break;
            hero_try_fire_or_click(hero);
            break;
        }
        if (attack->f4 != 1) break;
        if (hero->f64C != 0) break;
        if ((z = hero->weapon_busy) != 0) break;
        if (!((f32)attack->fC <= hero->anim_frame)) break;
        window = ((s32)hero->anim_frame - attack->fC) * 2;
        clamped = 1;
        if (window > z) clamped = window;
        if (clamped > 0xF) clamped = 0xF;
        if (hero->held_item != 0xF) clamped = 1;
        if (pad_pressed_within(button, clamped, 0, hero->pad) == 0 && (hero->pad->u.held & button) == 0) break;
        hero_try_fire_or_click(hero);
        break;
    }
    case 0xE: {
        s32 frames;

        frames = 5;
        if (hero->airborne_frames != 0) frames = 8;
        if ((u32)hero->state_type < 2 || hero->state_type == 0xC || hero->state_type == 4 || hero->state_type == 2 || hero->state_type == 0x1E
            || hero->state_type == 5 || hero->state == 0x1D || hero->state == 0x7D || hero->crouch_throwing != 0) {
            if (pad_pressed_within(button, frames, 0, hero->pad) == 0
                && ((hero->pad->u.held & button) == 0 || hero->f2310 < 0x10)) {
                break;
            }
            if (hero->swing_target_found != 0) {
                if (hero->grapple_target_found != 0) {
                    if (hero->swing_target_score < hero->pull_target_score) {
                        hero->grapple_target_found = 0;
                    } else {
                        hero->swing_target_found = 0;
                    }
                }
                if (hero->swing_target_found != 0 && hero->swing_cooldown == 0 && hero->state != 0x2B) {
                    change_state(hero, 0x2B);
                    break;
                }
            }
            if (hero->grapple_target_found != 0 && hero->swing_cooldown == 0) {
                change_state(hero, 0x23);
                break;
            }
            if (hero->gadget_target_found != 0) {
                change_state(hero, 0x8C);
            }
        }
        break;
    }
    case 8:
        if ((hero->state == 0x22 || hero->is_firing != 0) && hero->wrench_line_blocked == 0 && (zero = 0.0f, *(f32 *)&hero->f24D0 != zero)) {
            if (coll_test_line(&hero->f24D0, &hero->f750, 0x22, 0, 0) != 0
            && coll_test_line(&hero->fF0, &hero->f750, 2, 0, 0) != 0) {
            if (hero->state == 0x22) {
                change_state(hero, 0);
            } else {
                if (hero->state == 0 && hero->moby->anim_id == hero->fire_anim_id) {
                    hero_set_anim(hero, hero_get_weapon_anim(hero, 0), 0, -2.0f, 0);
                }
                hero->is_firing = 0;
                hero->f2658 = 0;
            }
            hero->f2665 = 0;
            hero->wrench_line_blocked = 1;
            }
        } else {
            hero->wrench_line_blocked = 0;
        }
        if (hero->state != 0x1D && hero->crouch_throwing == 0 && hero->is_firing == 0 && hero->state != 0x22) {
            s32 result = hero_peek_weapon_event(hero, 0, 1, 0);

            if (result == 8) {
                hero_equip_item_mobys(hero, -1);
            } else if (result == 4) {
                sound_play_moby(1, 0, hero->weapon_moby);
            }
        }
        break;
    }
    if (hero->state_frames == previous_state_frames && weapon_is_owned(hero->inventory, 0x11) != 0 && (u8)standing(hero) == 0
        && (hero->f3D0 & 0x0000FFFF0000FFFFUL) == 0 && hero->dash_tap_window != 0 && hero->input_lock_timer == 0 && hero->dash_cooldown == 0
        && hero->f438 == 0 && (weapon_is_owned(hero->inventory, 0x12) == 0 || hero->f2F8 == 0)
        && ((u32)hero->state_type < 2 || hero->state_type == 0xC || ((hero->state_type == 2 || hero->state_type == 4) && hero->f2F0 != 0))) {
        if (((HeroPad *)hero->pad)->pressed_buttons & pad_button_remap_for_player(8, hero->player_index)) {
            change_state(hero, 0x7D);
        }
    }
    {
        s32 extra = is_online_game == 1 ? 5 : 0;

        timer_tick_short(&hero->dash_tap_window);
        if (((HeroPad *)hero->pad)->pressed_buttons & pad_button_remap_for_player(8, hero->player_index)) {
            u16 left = hero->dash_button_frames - 15;

            hero->dash_tap_window = extra - left;
            hero->dash_button_frames = (f32)hero->dash_button_frames + hero->time_scale;
        } else {
            hero->dash_button_frames = 0;
        }
    }
    return hero->state_frames < previous_state_frames;
}
