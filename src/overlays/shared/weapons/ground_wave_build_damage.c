/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "ee_masks.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x26E4];
    u8 *inventory;
    u8 pad26E8[0x2EF0 - 0x26E8];
    s32 source;
    u8 pad2EF4[0x2FB0 - 0x2EF4];
    f32 scale;
} Player;

typedef struct {
    u8 pad00[0x1C];
    Player *player;
} Owner;

typedef struct {
    u8 pad00[0xAC];
    Owner *owner;
} Actor;

/* Slot 15 effect scale, 0.4f in every level. */
extern f32 damage_bonus_per_mod_l01;
/* Returns the slot effect value as a float. */
extern f32 weapon_get_level_value(s32, s32, s32, s32);
extern void damage_record_init(u8 *, s32, s32, vu0_q, f32);
extern s16 weapon_get_omega_mod(u8 *, s32);
extern u8 *weapon_def_get(s32, s32);
extern s32 alpha_mod_installed_count(const u8 *, s32, s32);

/* Fills a damage event for the shockwave from the owner's level and mods of weapon 15: damage
   value, one flag per special mod, and extra power and a stronger push for each copy of alpha
   mod 4. */
void ground_wave_build_damage(Actor *moby, vu0_q push, u8 *event)
{
    Owner *owner = moby->owner;
    Player *player = owner->player;
    f32 value;
    s32 mod_count;

    value = weapon_get_level_value((s32)player->inventory, 15, 0, (s32)player->scale);
    damage_record_init(event, player->source, 0x801, push, value);

    if (weapon_get_omega_mod(owner->player->inventory, 15) == 7)
        *(u32 *)(event + 0x14) = ee_set_flag(*(u32 *)(event + 0x14), 7);
    if (weapon_get_omega_mod(owner->player->inventory, 15) == 8)
        *(u32 *)(event + 0x14) = ee_set_flag(*(u32 *)(event + 0x14), 6);
    if (weapon_get_omega_mod(owner->player->inventory, 15) == 3)
        *(u32 *)(event + 0x14) = ee_set_flag(*(u32 *)(event + 0x14), 23);
    if (weapon_get_omega_mod(owner->player->inventory, 15) == 6)
        *(u32 *)(event + 0x14) = ee_set_flag(*(u32 *)(event + 0x14), 8);
    if (weapon_get_omega_mod(owner->player->inventory, 15) == 5)
        *(u32 *)(event + 0x14) = ee_set_flag(*(u32 *)(event + 0x14), 10);

    event[0x19] = weapon_def_get(15, 0)[0x2F];
    mod_count = alpha_mod_installed_count(owner->player->inventory, 15, 4);
    if (mod_count > 0) {
        u8 count = event[0x19];
        vu0_q vec;
        f32 factor;
        *(u32 *)(event + 0x14) |= 0x20;
        vec = *(vu0_q *)event;
        factor = damage_bonus_per_mod_l01;
        event[0x19] = count + mod_count;
        /* scale xyz by 1 + extra * factor (vector scale) */
        *(vu0_q *)event = vu0_scale_f(vec, (f32)mod_count * factor + 1.0f);
    }
}
