#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void mp_screen_setup_frame(u8 *, s32, u32);
extern void gui_manager_set_page_skip_draw_frames(s32);
extern void gui_element_set_visible(s32, s32);
extern void mp_screen_set_image(u8 *, s32, s32, s32, u32);
extern void mp_screen_start_widgets(u8 *);
extern void mp_profile_editor_fill_skin_options(u8 *);
extern void func_L00_00753168(s32);
extern void mp_preview_models_start(s32, s32, s32, s32, s32, s32, f32, f32, f32);
s32 mp_preview_model_value = 0;
s32 mp_profile_editor_saved_setting = 0;
s32 mp_preview_skin = -1;
extern s32 game_settings[];
extern u8 mp_profile_editor_was_opened;

/* Opens the profile editor: sets up its prompts and widgets, resets the five code progress
   counters, remembers the current skin and sets up the model preview for the selected one. */
void mp_profile_editor_open(u8 *screen) {
    s32 i;
    s32 v;

    mp_screen_setup_frame(screen, 0x17, 0xFFFFFFFF);
    gui_manager_set_page_skip_draw_frames(2);
    gui_element_set_visible(*(s32 *)(screen + 0x240) | 0x1C, 0);
    gui_element_set_visible(*(s32 *)(screen + 0x240) | 0x2A, 0);
    mp_screen_set_image(screen, 0x43, 1, 0x15, 0x16);
    mp_screen_set_image(screen, 0x44, 2, 3, 0xFFFFFFFF);
    mp_screen_start_widgets(screen);
    (*(void (**)(u8 *, s32, s32))(*(u8 **)(*(u8 **)(screen + 0xE0) + 0x58) + 0x20))(*(u8 **)(screen + 0xE0), 2, 0);
    mp_profile_editor_fill_skin_options(screen);
    *(s32 *)(screen + 0x260) = 1;
    func_L00_00753168(0xA);
    mp_preview_model_value = 0;
    for (i = 4; i >= 0; i--) {
        *(s32 *)(screen + 0x26C + i * 4) = -1;
    }
    (*(s32 (**)(u8 *, s32, f32, f32))(*(u8 **)(*(u8 **)(screen + 0xB0) + 0x58) + 0x58))(*(u8 **)(screen + 0xB0), 1, 0.4f, 0.0f);
    mp_profile_editor_was_opened = 1;
    mp_profile_editor_saved_setting = game_settings[3];
    v = (*(s32 (**)(u8 *))(*(u8 **)(*(u8 **)(screen + 0xD8) + 0x58) + 0xA8))(*(u8 **)(screen + 0xD8));
    mp_preview_skin = v;
    mp_preview_models_start(v, 1, 0x118, 0x1E0, 0x50, 0x17C, 0.04f, -0.66f, -2.26f);
}
