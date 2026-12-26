#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Context {
    u8 prefix[0x14];
    s32 index;
} Context;
typedef struct Manager {
    s32 first;
    Context *context;
} Manager;
typedef struct Rect {
    f32 x, y, z, w;
} Rect;

extern Manager gui_manager[];
extern void *gui_manager_init_ntsc(void);
extern s32 viewport_layout_for_view(s32);
extern void *viewport_get_record_ntsc(s32);
extern void gs_add_scissor(s32, s32, s32, s32);
extern f32 ui_screen_width, ui_screen_height, gui_clip_scale_x, gui_clip_scale_y;
extern Rect gui_clip_rects[];
/* Keep the retail gp-relative load. The strong definition is in src/pal/game/ui/gui/gui_clip_get_screen_bounds.c. */
s32 gui_clip_depth __attribute__((weak)) = 0;

/* Scales the current clip rectangle to screen units for the current view and sets it as the GS
   scissor. */
void gui_clip_apply(void)
{
    Manager *m = gui_manager;
    Context *state;
    f32 *v;
    Rect *t;

    if (!m->context)
        m = gui_manager_init_ntsc();
    state = m->context;
    v = viewport_get_record_ntsc(viewport_layout_for_view(state ? state->index : -1));
    t = &gui_clip_rects[gui_clip_depth];
    gs_add_scissor((s32)(t->x * ui_screen_width + v[0] * gui_clip_scale_x),
                  (s32)(t->z * ui_screen_width + v[0] * gui_clip_scale_x),
                  (s32)(t->y * ui_screen_height + v[2] * gui_clip_scale_y),
                  (s32)(t->w * ui_screen_height + v[2] * gui_clip_scale_y));
}
