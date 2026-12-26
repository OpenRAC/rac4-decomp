/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad_0000[0x26E4];
    s32 inventory;
} HeroInventoryView;

extern HeroInventoryView *D_0021EDB8;
extern void *local_hero_get(s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern f32 rand_range(f32, f32);
extern s32 weapon_add_experience(s32, s32, s32);

/* Gives weapon slot 8 one to two points of experience, plus half a point for each matching alpha
   mod; returns `weapon_add_experience`'s result. */
s32 weapon_slot8_add_experience(void) {
    f32 amount = 1.0f;
    HeroInventoryView *hero;

    hero = local_hero_get(0);
    if (hero != NULL) {
        amount = (f32)alpha_mod_installed_count(hero->inventory, 8, 6) * 0.5f + amount;
    }
    amount = amount + rand_range(0.0f, 1.0f);
    return weapon_add_experience(D_0021EDB8->inventory, 8, (s32)amount);
}
