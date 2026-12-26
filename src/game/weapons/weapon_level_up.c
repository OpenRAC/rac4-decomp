#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Type2 {
    u8 pad0[0x64];
    void *attached_moby;
} Type2;

typedef struct LevelUpWeaponMoby {
    u8 pad0[0xAC];
    Type2 *pvars;
    u8 padB0[0xC];
    s16 class_id;
} LevelUpWeaponMoby;

typedef struct Type3 {
    u8 pad0[0x20];
    s32 unk20;
} Type3;

extern s32 D_0021EDCC;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 D_0021F19C;
extern Type3 hud_texture_tables[];

extern void weapon_level_up_effect_spawn(void *, s32);
extern void weapon_level_up_queue_preview(s32 a, s32 b);
extern s32 weapon_get_max_level(s32 arg0);
extern void weapon_set_level(s32 arg0, s32 arg1, s32 arg2);
extern s16 weapon_get_level(s32 arg0, s32 arg1);
extern void weapon_set_ammo(s32, s32, s32);
extern s32 weapon_get_ammo(s32, s32);
extern s16 weapon_get_max_ammo(s32 arg0, s32 arg1);
extern void weapon_set_experience(s32, s32, s32);
extern s32 weapon_get_experience(s32 arg0, s32 arg1);
extern s32 weapon_get_level_experience(s32, s32);
extern void *weapon_def_get(s32 arg0, s32 arg1);
extern void weapon_level_up_popup_show(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void weapon_set_upgraded_appearance(void *, s32, s32);
extern void alpha_mod_add(s32, s32, s32, s32);
extern s32 weapon_get_level_mod(s32 arg0, s32 arg1);

/* Raises a weapon by one level, up to its maximum: keeps experience at least at the new level's
   threshold, shows the upgrade screen or a popup, awards the level's alpha mod below level 10,
   tops ammo up to 34% of maximum and updates the weapon moby. */
void weapon_level_up(s32 inventory, s32 weapon, LevelUpWeaponMoby *weapon_moby, s32 effect_arg, s32 popup_slot, s32 show_screen)
{
    s32 level;
    s32 new_level;
    s32 threshold;
    s32 small;
    s32 xp;
    s32 ammo_floor;
    s32 mod_popup_slot;
    Type2 *sub;

    level = weapon_get_level(inventory, weapon);
    new_level = level + 1;
    if (level == weapon_get_max_level(weapon)) {
        return;
    }
    threshold = weapon_get_level_experience(weapon, level);
    weapon_set_level(inventory, weapon, new_level);
    if (new_level == 0) {
        weapon_set_experience(inventory, weapon, 0);
    } else if (threshold >= 0) {
        xp = weapon_get_experience(inventory, weapon);
        if (xp < threshold) {
            xp = threshold;
        }
        weapon_set_experience(inventory, weapon, xp);
    }
    small = new_level < 10;
    if (!small) {
        if ((new_level + 1) % 10 != 0) {
            show_screen = 0;
        }
    }
    if ((is_online_game != 0 || D_0021EDD8 != 1) && show_screen != 0 && weapon >= 2 && D_0021F19C == 0) {
        hud_texture_tables[0].unk20 = 1;
        D_0021EDCC = 0;
        weapon_level_up_queue_preview(weapon, level);
        hud_texture_tables[0].unk20 = 0;
        if (weapon_moby != NULL) {
            if (weapon == 2 && weapon_moby->class_id == 0x1094 && effect_arg != 0 && weapon_moby->pvars->attached_moby != NULL) {
                weapon_level_up_effect_spawn(weapon_moby->pvars->attached_moby, effect_arg);
            }
            if (effect_arg != 0) {
                weapon_level_up_effect_spawn(weapon_moby, effect_arg);
            }
        }
    } else if (weapon_moby != NULL) {
        if (weapon == 2 && weapon_moby->class_id == 0x1094 && effect_arg != 0 && weapon_moby->pvars->attached_moby != NULL) {
            weapon_level_up_effect_spawn(weapon_moby->pvars->attached_moby, effect_arg);
        }
        weapon_level_up_popup_show(weapon, popup_slot, 200, new_level);
        if (effect_arg != 0) {
            weapon_level_up_effect_spawn(weapon_moby, effect_arg);
        }
    }
    if (small) {
        s32 mod = weapon_get_level_mod(weapon, new_level);
        mod_popup_slot = -1;
        if (is_online_game == 0 && D_0021EDD8 == 1) {
            mod_popup_slot = popup_slot;
        }
        alpha_mod_add(inventory, mod, mod_popup_slot, weapon);
    }
    ammo_floor = weapon_get_max_ammo(inventory, weapon) * 0.34f;
    if (*((u8 *)weapon_def_get(weapon, 0) + 0x28) != 0) {
        s32 ammo = weapon_get_ammo(inventory, weapon);
        weapon_set_ammo(inventory, weapon, ammo_floor < ammo ? ammo : ammo_floor);
    }
    if (weapon_moby != NULL) {
        weapon_set_upgraded_appearance(weapon_moby, weapon, weapon_get_level(inventory, weapon));
        if (weapon == 2 && weapon_moby->class_id == 0x1094) {
            sub = weapon_moby->pvars;
            if (sub->attached_moby != NULL) {
                weapon_set_upgraded_appearance(sub->attached_moby, 2, weapon_get_level(inventory, 2));
            }
        }
    }
}
