#include "common.h"
#include "pal/record_001F1480.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 ui_player_set_lock_owner_default_mp_menu();
extern s32 hero_pulse_part_color();
extern s32 func_00516810();
extern void hero_spawn_equipment_mobys(void *owner);
extern void hero_place_held_items();
extern void hero_update_item_slots(u8 *);
extern s32 hero_restore_current_weapon();
extern s32 weapon_is_owned();
extern s32 D_0021E734;
extern s32 D_0021DDB4__pal;

#define F(p, T, o) (*(T *)((u8 *)(p) + (o)))
extern u8 *match_rules;
typedef struct { u8 pad[0xA8]; u8 camera_modes[0x10]; } GameSettings;
extern GameSettings game_settings;
typedef s32 (*Fn1)(u8 *);

/* Per-frame update of the hero's equipment: sets its flags, creates, places and updates the item
   mobys, and in multiplayer handles the related color and button requests. */
void hero_update_equipment(u8 *hero) {
    s32 v;
    u8 *q;

    if (func_00516810(hero) || F(hero, s32, 0x25CC) == 0x8F) {
        F(hero, u8, 0x2664) = F(hero, u8, 0x2666) = 1;
    }
    if (func_00516810(hero) || (v = F(hero, s32, 0x25CC)) == 0x31 || v == 0x98 ||
        F(hero, s32, 0x25D4) == 3 || v == 0x8F || v == 0x12 ||
        D_0021DDB4__pal == 1 || D_0021DDB4__pal == 2) {
        F(hero, u8, 0x2668) = 1;
        F(hero, u8, 0x2663) = 1;
    } else {
        F(hero, u8, 0x2668) = 0;
        F(hero, u8, 0x2663) = 0;
    }
    if (F(hero, u8 *, 0x2340) != 0) {
        F(hero, u8 *, 0x2340)[0x23] = F(hero, u8 *, 0x2EF0)[0x23];
    }
    hero_spawn_equipment_mobys(hero);
    if (F(hero, s32, 0x2318) != 1) {
        if (game_settings.camera_modes[F(hero, s32, 0x2F10)]) {
            F(hero, s32, 0x2300) |= 8;
        } else if (F(hero, s32, 0x2300) & 8) {
            F(hero, s32, 0x2300) &= ~8;
        }
        if (D_0021E734 == 1) {
            if (!game_settings.camera_modes[F(hero, s32, 0x2F10)]) {
                F(hero, s32, 0x2300) |= 0x20;
            } else if (F(hero, s32, 0x2300) & 0x20) {
                F(hero, s32, 0x2300) &= ~0x20;
            }
        }
    }
    hero_place_held_items(hero, F(hero, u8 *, 0x2EF0));
    if (F(hero, u8 *, 0x2EF0)[0x31]) {
        hero_pulse_part_color(hero);
    }
    if (D_0021E734 == 1) {
        if (match_rules[0x32] && F(match_rules, s8, 0x34) && F(hero, s32, 0x2F14) == 1 &&
            (q = F(hero, u8 *, 0x22F0)) != 0) {
            v = (q[0x23] + F(hero, u8 *, 0x2EF0)[0x23]) >> 1;
            q[0x23] = v;
            if (F(F(hero, u8 *, 0x22F0), s16, 0xBC) == 0x1094) {
                F(F(F(hero, u8 *, 0x22F0), u8 *, 0xAC), u8 *, 0x64)[0x23] = v;
            }
        }
        if (D_0021E734 == 1 && F(match_rules, s8, 0x12) && F(hero, s32, 0x2EE8) && !F(hero, s32, 0x2EF4)) {
            if (!game_settings.camera_modes[F(hero, s32, 0x2F10)]) {
                if (F(F(hero, u8 *, 0x2F00), s32, 0x1A4) & 2) {
                    hero_restore_current_weapon(hero, 0);
                }
            } else if (F(F(hero, u8 *, 0x2F00), s32, 0x1A4) & 0x20) {
                hero_restore_current_weapon(hero, 0);
            }
        }
    }
    if (F(hero, u8, 0x266C) && F(hero, s32, 0x2318) == 0xE && F(hero, u8, 0x266D)) {
        ui_player_set_lock_owner_default_mp_menu(F(F(hero, u8 *, 0x14), Fn1, 0x4C)(hero), 2);
    }
    if (weapon_is_owned(F(hero, s32, 0x26E4), 10) || weapon_is_owned(F(hero, s32, 0x26E4), 9)) {
        message_request_once_after_delay(0x3324, 0x76F, 0xBB8, 2);
    }
    hero_update_item_slots(hero);
}
