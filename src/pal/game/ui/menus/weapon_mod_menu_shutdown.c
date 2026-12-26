#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 prefix[8];
    s32 f8;
    u8 pC[0x5C];
    s32 f68, f6C, f70;
} State;
extern State weapon_mod_menus[];
extern s32 D_00221980;
extern s32 D_00221988;
extern s32 message_voice_stop(void);
extern s32 gui_context_current_pal(void);
extern void ui_box_detach(s32, s32, s32, s32);
extern void weapon_mod_menu_release_gui(void);
extern void asset_cache_release_handle(s32);
extern void ui_menu_enter_pending_page(s32);
/* Resets the current context's weapon mod screen: detaches its four bindings, frees its three
   images and closes the screen. */
void weapon_mod_menu_shutdown(void)
{
    s32 index;
    State *state;
    message_voice_stop();
    index = gui_context_current_pal();
    state = (State *)((u32)weapon_mod_menus + (u32)index * 0x74);
    state->f8 = 0;
    ui_box_detach(index, 0, D_00221980, 0);
    ui_box_detach(index, 1, D_00221980, 0);
    ui_box_detach(index, 2, D_00221988, 0);
    ui_box_detach(index, 3, D_00221988, 0);
    weapon_mod_menu_release_gui();
    if (state->f70) {
        asset_cache_release_handle(state->f70);
        state->f70 = 0;
    }
    if (state->f68) {
        asset_cache_release_handle(state->f68);
        state->f68 = 0;
    }
    if (state->f6C) {
        asset_cache_release_handle(state->f6C);
        state->f6C = 0;
    }
    ui_menu_enter_pending_page(index);
}
