#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void split_screen_sort_views_by_time(s32, s32 *);
extern void split_screen_draw_view(s32, s32, s32, s32);
extern void viewport_apply_layout(s32);
extern void view_draw_frame(s32);
extern void func_L00_005C4BB0(s32);
extern s32 frame_draw_is_enabled(void);
extern void func_L00_005C5808(void);
extern void split_screen_fill_alpha_callback(void);
extern s32 frame_draw_layer_mask;
extern s32 split_screen_layout;
extern void *split_screen_view_overlays[];
extern s16 D_0023EADE[];

/* When `frame_draw_is_enabled` returns 1, either runs `view_draw_frame` or, with `split_screen_layout` set,
   installs `split_screen_fill_alpha_callback` as both callbacks when needed and runs two passes between buffer
   pairs; always ends with func_L00_005C5808. */
void frame_draw_main_views(void) {
    s32 buffers[2];

    if (frame_draw_is_enabled() == 1) {
        func_L00_005C4BB0(0);
        frame_draw_layer_mask = 0x100FF;
        if (split_screen_layout == 0) {
            view_draw_frame(0);
        } else {
            split_screen_sort_views_by_time(2, buffers);
            if (D_0023EADE[0] == 0) {
                split_screen_view_overlays[0] = split_screen_fill_alpha_callback;
                split_screen_view_overlays[1] = split_screen_fill_alpha_callback;
            }
            split_screen_draw_view(buffers[0], buffers[0] + 1, 1, 0);
            split_screen_draw_view(buffers[1], buffers[1] + 1, 0, 1);
            viewport_apply_layout(0);
        }
    }
    func_L00_005C5808();
}
