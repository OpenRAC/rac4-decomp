/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct GuiPage {
    u8 pad0[0x58];
    void *elements[0x23];
    void *screens[16];
    u8 pad124[0x1C4 - 0x124];
    s32 current_place;
    s32 view_index;
    u8 pad1CC[0x2670 - 0x1CC];
    s32 skip_draw_frames;
} GuiPage;

typedef struct {
    u8 pad0[0x10];
    f32 reference_width;
    f32 reference_height;
} GuiView;

extern s32 viewport_layout_for_view(s32);
extern GuiView *viewport_get_record(s32);
extern u8 widescreen_enabled[];
extern s32 *hero_count_ptr;
extern void gui_set_text_scale(f32, f32);
extern void gui_set_reference_size(f32, f32);
extern void gui_clip_reset(void);
extern s32 gui_id_base_get(void *);
extern void gui_screen_run_pre_draw(void *);
extern void gui_screen_run_post_draw(void *);
extern void gui_element_draw(void *, void *, void *, f32);

/* Draws a page: sets the clip rectangle for its view, runs the running screens' pre-draw
   callbacks, draws the root elements unless the skip counter is running (which it counts down),
   then the post-draw callbacks. */
void gui_page_draw(GuiPage **page) {
    GuiView *view = viewport_get_record(viewport_layout_for_view((*page)->view_index));
    s32 i;
    s32 j;
    s32 off;
    s32 base;
    if (widescreen_enabled[0] != 0 && *hero_count_ptr == 2) {
        gui_set_text_scale(view->reference_width, 1.0f);
    }
    gui_set_reference_size(view->reference_width, view->reference_height);
    gui_clip_reset();
    for (i = 0; i < 16; i++) {
        (*page)->current_place = i;
        if ((*page)->screens[i] != NULL) {
            if (gui_id_base_get((*page)->screens[i]) == 1) {
                gui_screen_run_pre_draw((*page)->screens[i]);
            }
        }
    }
    if ((*page)->skip_draw_frames <= 0) {
        vu0_q m[3];
        vu0_q c = vu0_rotated_axis();
        vu0_q b = vu0_rotate_lanes(c);
        vu0_q a = vu0_rotate_lanes(b);
        (*page)->current_place = -1;
        m[0] = a;
        m[2] = c;
        m[1] = b;
        for (j = 0; j < 0x23; j++) {
            off = j << 2;
            base = (s32)*page;
            if (*(s32 *)(off + base + 0x58) != 0) {
                off += 0x58;
                gui_element_draw(*(void **)(off + base), (void *)base, m, 1.0f);
            }
        }
    } else {
        (*page)->skip_draw_frames = (*page)->skip_draw_frames - 1;
    }
    for (i = 0; i < 16; i++) {
        (*page)->current_place = i;
        if ((*page)->screens[i] != NULL) {
            if (gui_id_base_get((*page)->screens[i]) == 1) {
                gui_screen_run_post_draw((*page)->screens[i]);
            }
        }
    }
    (*page)->current_place = -1;
}
