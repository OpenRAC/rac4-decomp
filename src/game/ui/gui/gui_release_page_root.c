#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void *gui_manager_init();
extern void gui_page_release_root(s32, s32);
extern s32 gui_manager_short_view[];

/* Releases the object held in the numbered slot of the current page (`gui_page_release_root`). Returns 1
   when there is a current page. */
s32 gui_release_page_root(s32 slot) {
    void *manager;
    void *temp_v1;
    s32 page;
    s32 released;

    released = 0;
    temp_v1 = gui_manager_short_view;
    if (*(void **)((u8 *)temp_v1 + 4) != NULL) {
        manager = temp_v1;
    } else {
        manager = gui_manager_init();
    }
    temp_v1 = *(void **)((u8 *)manager + 4);
    page = 0;
    if (temp_v1 != NULL) {
        page = *(s32 *)((u8 *)temp_v1 + (*(s32 *)((u8 *)temp_v1 + 0x14) << 2));
    }
    if (page != 0) {
        released = 1;
        gui_page_release_root(page, slot);
    }
    return released;
}
