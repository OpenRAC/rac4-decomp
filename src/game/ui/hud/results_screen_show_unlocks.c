#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 image_index;
    s32 name_text_id;
} Type3096A8Entry;

typedef struct {
    s32 step;
    u8 pad4[0x2C];
    Type3096A8Entry unlocks[3];
    u8 pad78[0x4];
    s32 hold_timer;
    s32 current_unlock;
    u8 pad84[0xDC];
    u8 step_started;
    u8 pad161[3];
    s32 unlock_count;
    u8 pad168[0xC];
    s32 picture_asset;
} ResultsScreenState;

extern s32 text_get(s32);
extern f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum);
extern void ui_play_sound(s32 arg0);
extern u32 asset_cache_request(void *descriptor, s32 sectorBase);
extern void asset_cache_release_handle(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern void gui_element_get_position(s32, void *, f32 *);
extern s32 gui_element_set_text(u32, s32);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_image_set_source(u32 id, u32 value);
extern s32 results_screen_widgets;
extern u8 unlock_image_assets[];
extern ResultsScreenState results_screen_state;

u8 results_unlock_sliding_in = 1;
u8 results_unlock_item_loaded = 0;

/* Shows each unlocked item in turn: sets its name and picture, slides the two halves in, holds,
   slides them out, and advances after the last one. */
void results_screen_show_unlocks(void) {
    f32 sp0;
    f32 sp4;
    f32 target_x;
    Type3096A8Entry *unlock;
    s32 handle;

    if (results_screen_state.unlock_count == 0) {
        results_screen_state.step_started = 0;
        results_screen_state.step++;
        return;
    }
    if (results_unlock_item_loaded == 0) {
        results_unlock_item_loaded = 1;
        unlock = &results_screen_state.unlocks[results_screen_state.current_unlock];
        handle = ui_id_offset(&results_screen_widgets, 0x3A);
        gui_element_set_text(handle, text_get(unlock->name_text_id));
        if (results_screen_state.picture_asset != 0) {
            asset_cache_release_handle(results_screen_state.picture_asset);
        }
        results_screen_state.picture_asset = asset_cache_request(unlock_image_assets + unlock->image_index * 8, -1);
        gui_element_set_image_index(ui_id_offset(&results_screen_widgets, 0x34), 1);
        gui_image_set_source(ui_id_offset(&results_screen_widgets, 0x34), results_screen_state.picture_asset);
    }
    if (results_screen_state.step_started == 0) {
        results_screen_state.step_started = 1;
        if (results_unlock_sliding_in != 0) {
            ui_play_sound(0x2B);
        } else {
            ui_play_sound(0x2D);
        }
    }
    gui_element_get_position(ui_id_offset(&results_screen_widgets, 0x2E), &sp0, &sp4);
    sp0 -= 0.5f;
    target_x = 0.75f;
    if (results_unlock_sliding_in != 0) {
        target_x = 0.0f;
    }
    if (math_approach_fraction(&sp0, target_x, 0.0f, 0.05f) != 0.0f) {
        gui_element_set_position(ui_id_offset(&results_screen_widgets, 0x2E), sp0 + 0.5f, sp4);
        gui_element_set_position(ui_id_offset(&results_screen_widgets, 0x36), 0.5f - sp0, sp4);
        return;
    }
    if (results_unlock_sliding_in != 0) {
        results_screen_state.hold_timer = 0x78;
        results_screen_state.step_started = 0;
        results_unlock_sliding_in = 0;
        ui_play_sound(0x2C);
        return;
    }
    if (results_screen_state.current_unlock < results_screen_state.unlock_count - 1) {
        results_unlock_sliding_in = 1;
        results_unlock_item_loaded = 0;
        gui_element_set_position(ui_id_offset(&results_screen_widgets, 0x2E), -0.25f, sp4);
        gui_element_set_position(ui_id_offset(&results_screen_widgets, 0x36), 1.25f, sp4);
        results_screen_state.step_started = 0;
        results_screen_state.current_unlock++;
        return;
    }
    results_unlock_sliding_in = 1;
    results_unlock_item_loaded = 0;
    results_screen_state.current_unlock = 0;
    results_screen_state.step_started = 0;
    results_screen_state.step++;
}
