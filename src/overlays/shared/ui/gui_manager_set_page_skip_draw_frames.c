#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void *func_00698D80();
extern void gui_manager_set_skip_draw_frames(s32, s32);
extern s32 gui_manager_level[];

/* Sets the skip-draw frame count of the manager's current page. Returns 1 when there is a
   current page, else 0. */
s32 gui_manager_set_page_skip_draw_frames(s32 frames) {
    void *manager;
    void *data;
    s32 page;
    s32 result;

    result = 0;
    data = gui_manager_level;
    if (*(void **)((u8 *)data + 4) != NULL) {
        manager = data;
    } else {
        manager = func_00698D80();
    }
    data = *(void **)((u8 *)manager + 4);
    page = 0;
    if (data != NULL) {
        page = *(s32 *)((u8 *)data + (*(s32 *)((u8 *)data + 0x14) << 2));
    }
    if (page != 0) {
        result = 1;
        gui_manager_set_skip_draw_frames(page, frames);
    }
    return result;
}
