#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

/* Writes the two command values and restores the saved scalar state. */
extern s32 gui_saved_font;
extern s32 vram_depth_buffer_address[];
extern f32 gui_saved_fov_tangent, camera_fov_tangent[];
extern void font_select(s32);
extern void gs_add_register_write(s32, u64, s32);
extern void view_setup_projection(void);
/* Restores the saved font and render parameter and sets GS registers 0x4E and 0x47 back after
   GUI drawing. */
void gui_draw_end(void)
{
    font_select(gui_saved_font);
    gs_add_register_write(0x4E, 0x31000000 | (vram_depth_buffer_address[0] >> 13), 0);
    gs_add_register_write(0x47, 0x3000D, 0);
    camera_fov_tangent[0] = gui_saved_fov_tangent;
    view_setup_projection();
}
