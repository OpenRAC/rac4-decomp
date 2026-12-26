#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Page {
    u8 pad0[0x10];
    f32 fade_progress;
    u8 pad14[0x118];
    f32 left;
    f32 right;
    f32 top;
    f32 bottom;
    u8 pad13C[0x34];
} Page;

extern Page map_views[];
extern s32 map_frame_gui;
extern s32 gui_context_current_pal(void);
extern void gui_context_set_anim_frame(s32 *, s32, f32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern s32 gui_element_get_rect(s32, f32 *, f32 *, f32 *, f32 *);
extern void gui_element_set_rect_corners_pal(s32, f32, f32, f32, f32);
extern void gui_element_set_position(s32, f32, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern void gui_element_set_alpha_pal(s32, f32);

// Reads a widget's rectangle into the page, nudges its top and bottom
// down a little and places the frame corners and the fade on it.
void map_frame_update(void)
{
    s32 ctx = gui_context_current_pal();
    f32 zero = 0.0f;
    f32 *left;
    f32 *top;
    f32 *right;
    f32 *bottom;
    s32 h;

    gui_context_set_anim_frame(&map_frame_gui, -1, map_views[ctx].fade_progress + map_views[ctx].fade_progress);
    h = ui_id_offset_pal(&map_frame_gui, 1);
    left = &map_views[ctx].left;
    top = &map_views[ctx].top;
    right = &map_views[ctx].right;
    bottom = &map_views[ctx].bottom;
    gui_element_get_rect(h, left, top, right, bottom);
    *top += 0.004464286f;
    *bottom += 0.004464286f;
    gui_element_set_rect_corners_pal(0x70001, *left, *top, *right, *bottom);
    gui_element_set_position(0x70003, zero, zero);
    gui_element_set_position(0x70004, *right - *left, zero);
    gui_element_set_position(0x70005, zero, *bottom - *top);
    gui_element_set_position(0x70006, *right - *left, *bottom - *top);
    gui_element_set_alpha_pal(0x70008, lerp_float_pal(0.85f, 0.375f, map_views[ctx].fade_progress));
}
