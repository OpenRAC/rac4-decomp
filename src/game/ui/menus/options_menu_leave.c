#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    char p0[8];
    void *first_image_handle;
    void *second_image_handle;
} OptionsMenuState;
extern OptionsMenuState options_menu_states[];
extern s32 options_menu_page;
extern s32 gui_context_current(void);
extern void ui_box_detach(s32, s32, s32, s32);
extern void options_menu_release(void);
void asset_cache_release_handle(s32 arg0);
void ui_menu_enter_pending_page(s32 arg0);

/* Resets the active state and releases its two associated objects. */
void options_menu_leave(void)
{
    s32 i = gui_context_current();
    OptionsMenuState *p = &options_menu_states[i];
    ui_box_detach(i, 0, options_menu_page, 0);
    options_menu_release();
    if (p->first_image_handle) {
        asset_cache_release_handle(p->first_image_handle);
        p->first_image_handle = 0;
    }
    if (p->second_image_handle) {
        asset_cache_release_handle(p->second_image_handle);
        p->second_image_handle = 0;
    }
    ui_menu_enter_pending_page(i);
}
