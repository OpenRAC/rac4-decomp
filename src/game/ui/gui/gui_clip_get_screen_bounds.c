#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct GuiManagerState {
    char pad0[0x14];
    s32 current_page;
} GuiManagerState;

typedef struct GuiManager {
    s32 f0;
    GuiManagerState *state;
} GuiManager;

typedef struct GuiClipRect {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
} GuiClipRect;

extern void *viewport_get_record(s32 arg0);
extern s32 viewport_layout_for_view(s32);
extern GuiManager *gui_manager_init(void);

s32 gui_clip_depth = 0;
extern f32 ui_screen_width;
extern f32 ui_screen_height;
extern GuiManager gui_manager[];
extern GuiClipRect gui_clip_rects[];

/* Returns the current clip rectangle in screen units (left, right, top, bottom) for the current
   view. */
void gui_clip_get_screen_bounds(s32 *left, s32 *right, s32 *top, s32 *bottom) {
    GuiManager *p;
    s32 id;
    f32 *v;
    GuiClipRect *t;

    if (gui_manager[0].state != 0) {
        p = gui_manager;
    } else {
        p = gui_manager_init();
    }
    id = -1;
    if (p->state != 0) {
        id = p->state->current_page;
    }
    v = viewport_get_record(viewport_layout_for_view(id));
    t = &gui_clip_rects[gui_clip_depth];
    *left = t->left * ui_screen_width + v[0] * 512.0f;
    *right = t->right * ui_screen_width + v[0] * 512.0f;
    *top = t->top * ui_screen_height + v[2] * 416.0f;
    *bottom = t->bottom * ui_screen_height + v[2] * 416.0f;
}
