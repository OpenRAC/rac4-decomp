#include "weapon_scale.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    char pad[0x7C];
    f32 f7C;
    char tail[0x38];
} Type1;
typedef struct {
    char pad[0x26E4];
    s32 h;
} Type2;
extern Type1 quick_select[];
extern s32 D_00221650;
extern s32 is_online_game;
extern void gui_element_set_fill_fraction(s32, s32, s32, f32, f32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 func_004A86E0(void);
extern s32 gui_context_current(void);
extern Type2 *local_hero_get(s32 arg0);
extern s32 weapon_get_level(s32 arg0, s32 arg1);
extern s32 weapon_get_experience(s32 arg0, s32 arg1);
extern f32 weapon_get_level_progress(s32 arg0, s32 arg1);

/* Updates the quick select's upgrade bar with the highlighted weapon's progress. */
void func_004A8F68(void)
{
    s32 player = gui_context_current();
    Type2 *hero = local_hero_get(player);
    Type1 *menu = &quick_select[player];
    s32 weapon = func_004A86E0();
    f32 fraction;
    s32 a;
    s32 b;

    if (is_online_game == 1) {
        a = weapon_get_level(hero->h, weapon);
        b = weapon_get_experience(hero->h, weapon);
        fraction = (f32)b / (f32)weapon_level_stats_get(weapon, a)->limit;
    } else {
        fraction = weapon_get_level_progress(hero->h, weapon);
    }
    if (weapon == 0) {
        fraction = 0.0f;
    }
    if (fraction != menu->f7C) {
        s32 h;
        menu->f7C = fraction;
        h = ui_id_offset(&D_00221650, 0x2D);
        gui_element_set_fill_fraction(h, ui_id_offset(&D_00221650, 0x2E), 0, fraction, 0.0f);
    }
}
