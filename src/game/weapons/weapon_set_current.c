#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    u8 pad2C[0x98 - 0x2C];
    s32 flags;
    u8 pad9C[0xB8 - 0x9C];
} Type308108;

typedef struct {
    u8 pad0[0x28];
    u8 unk28;
} Type548D28;

extern u8 ui_player_get_weapon_override(s32 arg0);
extern s32 ui_player_get_equipped_weapon(s32 arg0);
extern s32 ui_player_try_equip_weapon(s32 a0, s32 a1);
extern void quick_select_clear_weapon_override(s32 arg0);
extern void recent_weapons_shuffle(s32 index, s32 count, s32 seed);
extern s32 recent_weapons_count(s32 index);
extern s32 *weapon_current_slot(s32 index);
extern void quick_select_request_split_redraw(void);
extern void dpad_hud_request_redraw(void);
extern s32 weapon_is_selectable(s32);
extern Type548D28 *weapon_def_get(s32 arg0, s32 arg1);

extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 recent_weapons[][3];
extern Type308108 quick_select[];

/* Makes a weapon the player's current one, updating the recent weapon list and keeping two
   split-screen players from sharing a weapon. Returns 0 when `weapon_is_selectable` rejects the weapon. */
s32 weapon_set_current(s32 player, s32 weapon, s32 no_equip) {
    Type308108 *menu;
    Type308108 *other;
    s32 *current;
    s32 *row;
    s32 i;
    s32 n;
    s32 mode;
    s32 o;

    menu = &quick_select[player];
    current = weapon_current_slot(player);
    if (weapon_is_selectable(weapon) == 0) {
        return 0;
    }
    if (*current != weapon && ui_player_get_weapon_override(player) == 0) {
        if (weapon_def_get(weapon, 0)->unk28 == 0) {
            if (weapon_def_get(*current, 0)->unk28 != 0) {
                menu->unk28 = *current;
                current = &menu->unk28;
            }
        } else if (weapon_def_get(*current, 0)->unk28 != 0) {
            n = 2;
            row = recent_weapons[player];
            for (i = 0; i < 3; row++, i++) {
                if (*row == weapon || *row == 0) {
                    n = i;
                    break;
                }
            }
            for (; n > 0; n--) {
                recent_weapons[player][n] = recent_weapons[player][n - 1];
            }
        }
    }
    *current = weapon;
    quick_select[player].flags |= 9;
    if (is_online_game == 0) {
        mode = D_0021EDD8;
        if (mode == 1) {
            other = player == 0 ? &quick_select[1] : &quick_select[0];
            if (recent_weapons[player][0] == recent_weapons[player == 0][0]) {
                o = player == 0;
                recent_weapons_shuffle(o, recent_weapons_count(o), 1);
                if (ui_player_get_equipped_weapon(o) != mode && other->unk28 == 0 && other->unk24 == 0 && no_equip == 0) {
                    ui_player_try_equip_weapon(o, *weapon_current_slot(o));
                }
            } else if (menu->unk28 == other->unk28 && menu->unk28 != 0) {
                quick_select_clear_weapon_override(player == 0);
            }
            quick_select_request_split_redraw();
            dpad_hud_request_redraw();
        }
    }
    return 1;
}
