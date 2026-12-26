#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct HeroVtable {
    u8 unknown0[0x4C];
    s32 (*identifier)(void *);
} HeroVtable;

extern s32 is_online_game;
extern u8 *local_hero_get_pal(s32 context);
extern u8 *hero_get_by_index(s32 context);
extern s32 alpha_mod_installed_count(void *inventory, s32 slot, s32 kind);
extern f32 rand_range_pal(f32 first, f32 last);
extern s32 weapon_add_experience_pal(void *inventory, s32 slot, s32 amount);
extern void weapon_level_up(void *inventory, s32 slot, void *object,
                          void *data, s32 identifier, s32 notify);

/* Adds a randomly rounded amount, boosted by 50% per matching mod, to weapon slot 8 of the hero
   given by the object's variables and announces the change; probably weapon experience. */
void homing_device_add_experience(void *moby, s32 amount)
{
    f32 value = (f32)amount;
    u8 *pvars = *(u8 **)((u8 *)moby + 0xAC);
    u8 *hero = local_hero_get_pal(0);
    s32 result;
    if (hero) {
        result = alpha_mod_installed_count(*(void **)(hero + 0x26E4), 8, 6);
        value += (f32)result * 0.5f * value;
    }
    value += rand_range_pal(0.0f, 1.0f);
    hero = hero_get_by_index(pvars[0x16]);
    if (is_online_game != 1) {
        result = weapon_add_experience_pal(*(void **)(hero + 0x26E4), 8, (s32)value);
        if (result) {
            void *entity = *(void **)(hero + 0x22F0);
            HeroVtable *vtable = *(HeroVtable **)(hero + 0x14);
            s32 id = vtable->identifier(hero);
            weapon_level_up(*(void **)(hero + 0x26E4), 8, entity,
                          hero + 0x2ED2, id, 1);
        }
    }
}
