#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
f32 gui_saved_fov_tangent = 0;
s32 gui_saved_font = 0;
u8 gui_draw_begun_flag = 0;
extern f32 view_render_params[];
extern s32 font_current, game_state;
extern u8 D_0021EE18;
extern void view_setup_projection(void);
extern void gs_add_register_write(s32, u64, s32);
/* Saves a render parameter and sets it to 0.62, refreshes the view, sets GS register 0x47 and
   remembers the current font; `gui_draw_begun_flag` is set when the game state or D_0021EE18 is nonzero. */
void gui_draw_begin(void) {
    gui_saved_fov_tangent = view_render_params[44];
    view_render_params[44] = 0.62f;
    view_setup_projection();
    gs_add_register_write(0x47, 0x33001, 0);
    gui_saved_font = font_current;
    if (game_state != 0) {
        gui_draw_begun_flag = 1;
    } else if (D_0021EE18 != 0) {
        gui_draw_begun_flag = 1;
    } else {
        gui_draw_begun_flag = 0;
    }
}
