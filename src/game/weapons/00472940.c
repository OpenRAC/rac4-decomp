/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad_0000[0x26E4];
    s32 field_26E4;
} Struct_unk_26E4;

extern Struct_unk_26E4 *D_0021EDB8;
extern void *local_hero_get(s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern f32 rand_range(f32, f32);
extern void weapon_add_experience(s32, s32, s32);

/* Gives weapon slot 8 one to two points of experience, plus half a point for each matching alpha
   mod; returns `weapon_add_experience`'s result. */
void func_00472940(void) {
    f32 amount = 1.0f;
    Struct_unk_26E4 *hero;

    hero = local_hero_get(0);
    if (hero != NULL) {
        amount = (f32)alpha_mod_installed_count(hero->field_26E4, 8, 6) * 0.5f + amount;
    }
    amount = amount + rand_range(0.0f, 1.0f);
    weapon_add_experience(D_0021EDB8->field_26E4, 8, (s32)amount);
}
