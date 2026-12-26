#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 step;
    u8 pad4[0x78];
    s32 hold_frames;
    s32 reward_index;
    u8 pad84[0xDC];
    u8 step_started;
    u8 pad161[0x13];
    s32 icon_image;
} ResultsScreen;

extern ResultsScreen results_screen_state;
extern s32 results_screen_widgets;
extern u8 unlock_image_assets[][8];

u8 results_bonus_reward_loaded = 0;
s32 results_bonus_reward_step = 0;
union FloatBits {f32 value; u32 bits;}; union FloatBits results_bonus_reward_grow_fraction = {0.0f};

extern s32 challenge_new_special_mask(void);
extern void *ui_id_offset(void *, s32);
extern void gui_element_get_position(void *, f32 *, f32 *);
extern u8 *mission_rewards_find(s32, s32);
extern s32 text_get(s32);
extern s32 gui_element_set_text(void *, s32);
extern void gui_element_set_size(void *, f32, f32);
extern void gui_element_set_image_index(void *, s32);
extern s32 gui_element_set_color(void *, u32);
extern void gui_element_set_alpha(void *, f32);
extern void gui_element_set_position(void *, f32, f32);
extern void asset_cache_release_handle(s32);
extern s32 asset_cache_request(void *, s32);
extern void gui_image_set_source(void *, s32);
extern void ui_play_sound(s32);
extern f32 math_approach_fraction(f32 *, f32, f32, f32);
extern f32 lerp_float(f32, f32, f32);

/* Shows each reward set in the `challenge_new_special_mask` mask in turn with the same slide and icon
   animation, using records of kind 7. */
void results_screen_show_bonus_rewards(void) {
    s32 mask;
    f32 sp0;
    f32 sp4;
    u8 *reward;
    f32 icon_size;

    mask = challenge_new_special_mask();
    if (mask == 0) {
        results_screen_state.step += 1;
        return;
    }

    while (((mask >> results_screen_state.reward_index) ^ 1) & 1) {
        results_screen_state.reward_index += 1;
        if (results_screen_state.reward_index >= 5) {
            results_screen_state.reward_index = 0;
            results_bonus_reward_grow_fraction.value = 0.0f;
            results_screen_state.step += 1;
            results_bonus_reward_step = 0;
            results_bonus_reward_loaded = 0;
            return;
        }
    }

    gui_element_get_position(ui_id_offset(&results_screen_widgets, 0x2E), &sp0, &sp4);
    sp0 -= 0.5f;
    if (results_bonus_reward_loaded == 0) {
        results_bonus_reward_loaded = 1;
        reward = mission_rewards_find(7, results_screen_state.reward_index);
        gui_element_set_text(ui_id_offset(&results_screen_widgets, 0x3A), text_get(*(s32 *)(reward + 0x14)));
        gui_element_set_size(ui_id_offset(&results_screen_widgets, 0x35), 0.11f, 0.11f * 1.33333f);
        gui_element_set_image_index(ui_id_offset(&results_screen_widgets, 0x35), 0x7548);
        gui_element_set_color(ui_id_offset(&results_screen_widgets, 0x35), 0x80D0D0D0);
        gui_element_set_alpha(ui_id_offset(&results_screen_widgets, 0x35), 1.0f);
        sp0 = -0.75f;
        gui_element_set_position(ui_id_offset(&results_screen_widgets, 0x2E), -0.25f, sp4);
        gui_element_set_position(ui_id_offset(&results_screen_widgets, 0x36), 1.25f, sp4);
        if (results_screen_state.icon_image != 0) {
            asset_cache_release_handle(results_screen_state.icon_image);
        }
        results_screen_state.icon_image = asset_cache_request(unlock_image_assets[*(s32 *)(reward + 0x10)], -1);
        gui_element_set_image_index(ui_id_offset(&results_screen_widgets, 0x34), 1);
        gui_image_set_source(ui_id_offset(&results_screen_widgets, 0x34), results_screen_state.icon_image);
    }

    switch (results_bonus_reward_step) {
        case 0:
            ui_play_sound(0x2B);
            results_bonus_reward_step += 1;
            /* fallthrough */
        case 1:
            if (math_approach_fraction(&sp0, 0.0f, 0.0f, 0.05f) != 0.0f) {
                gui_element_set_position(ui_id_offset(&results_screen_widgets, 0x2E), sp0 + 0.5f, sp4);
                gui_element_set_position(ui_id_offset(&results_screen_widgets, 0x36), 0.5f - sp0, sp4);
                return;
            }
            ui_play_sound(0x36);
            results_screen_state.hold_frames = 0x3C;
            results_bonus_reward_step += 1;
            return;

        case 2:
            ui_play_sound(0x2C);
            gui_element_set_image_index(ui_id_offset(&results_screen_widgets, 0x35), 0x7549);
            gui_element_set_color(ui_id_offset(&results_screen_widgets, 0x35), 0x80D0D0D0);
            results_bonus_reward_step += 1;
            /* fallthrough */
        case 3:
            if (math_approach_fraction(&results_bonus_reward_grow_fraction.value, 1.0f, 0.0f, 0.05f) != 0.0f) {
                icon_size = lerp_float(0.11f, 0.3f, results_bonus_reward_grow_fraction.value);
                gui_element_set_size(ui_id_offset(&results_screen_widgets, 0x35), icon_size, icon_size * 1.33333f);
                gui_element_set_alpha(ui_id_offset(&results_screen_widgets, 0x35), 1.0f - results_bonus_reward_grow_fraction.value);
                return;
            }
            results_screen_state.hold_frames = 0x3C;
            results_bonus_reward_step += 1;
            return;

        case 4:
            ui_play_sound(0x2D);
            results_bonus_reward_step += 1;
            /* fallthrough */
        case 5:
            if (math_approach_fraction(&sp0, 0.75f, 0.0f, 0.05f) != 0.0f) {
                gui_element_set_position(ui_id_offset(&results_screen_widgets, 0x2E), sp0 + 0.5f, sp4);
                gui_element_set_position(ui_id_offset(&results_screen_widgets, 0x36), 0.5f - sp0, sp4);
                return;
            }
            results_bonus_reward_grow_fraction.value = 0.0f;
            results_bonus_reward_step = 0;
            results_bonus_reward_loaded = 0;
            results_screen_state.reward_index += 1;
            return;
    }
}

