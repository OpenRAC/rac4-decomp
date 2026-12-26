#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    u8 ***pages;
} GuiManager;

extern s32 gui_page_get_resource(u8 **a0);
extern void *gui_manager_init(void);
extern s32 gui_element_set_anim_frame(void *context, u32 id, f32 time);
extern s32 gui_context_select(s32 a);
extern s32 gui_context_current(void);

extern GuiManager gui_manager_short[];

/* In context `context` (the current one when negative), sets the animation of element *element_id to frame
   `frame`, then restores the context. Does nothing when the id is zero. */
void gui_context_set_anim_frame(u32 *element_id, s32 context, f32 frame) {
    s32 previous_context;
    GuiManager *mgr;
    s32 idx;
    u8 ***arr;
    u8 **entry;

    if (*element_id != 0) {
        if (context < 0) {
            context = gui_context_current();
        }
        previous_context = gui_context_current();
        gui_context_select(context);
        mgr = (gui_manager_short[0].pages != 0) ? gui_manager_short : (GuiManager *)gui_manager_init();
        idx = gui_context_current();
        arr = mgr->pages;
        if (arr != 0 && (u32)idx < 8) {
            entry = *(u8 ***)((u32)arr + (idx << 2));
        } else {
            entry = 0;
        }
        gui_element_set_anim_frame((void *)gui_page_get_resource(entry), *element_id, frame);
        gui_context_select(previous_context);
    }
}
