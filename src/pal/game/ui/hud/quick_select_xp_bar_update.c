#include "weapon_scale.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern u8 quick_select_pal[];
extern s32 is_online_game;
extern s32 quick_select_widgets_pal;
extern s32 gui_context_current_pal(void);
extern void *local_hero_get_pal(s32);
extern s32 quick_select_get_highlighted_weapon(void);
extern s32 weapon_get_level_pal(void *, s32);
extern s32 weapon_get_experience_pal(void *, s32);
extern f32 weapon_get_level_progress(void *, s32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern void gui_element_set_fill_fraction_pal(s32, s32, s32, f32, f32);

/* Updates the quick select's upgrade bar with the highlighted weapon's progress. */
void quick_select_xp_bar_update(void)
{
    s32 index = gui_context_current_pal();
    u8 *object = local_hero_get_pal(index);
    u8 *record = (u8 *)((u32)quick_select_pal + (u32)index * 0xB8);
    s32 context = quick_select_get_highlighted_weapon();
    f32 value;

    if (is_online_game == 1) {
        s32 first = weapon_get_level_pal(*(void **)(object + 0x26E4), context);
        s32 second = weapon_get_experience_pal(*(void **)(object + 0x26E4), context);
        const WeaponStatSlot *table = weapon_level_stats_get(context, first);
        f32 numerator = (f32)second;
        f32 denominator = (f32)table->limit;
        value = numerator / denominator;
    } else {
        value = weapon_get_level_progress(*(void **)(object + 0x26E4), context);
    }
    if (context == 0) {
        value = 0.0f;
    }
    if (value == *(f32 *)(record + 0x7C)) {
        return;
    }
    *(f32 *)(record + 0x7C) = value;
    {
        s32 first = ui_id_offset_pal(&quick_select_widgets_pal, 0x2D);
        s32 second = ui_id_offset_pal(&quick_select_widgets_pal, 0x2E);
        gui_element_set_fill_fraction_pal(first, second, 0, value, 0.0f);
    }
}
