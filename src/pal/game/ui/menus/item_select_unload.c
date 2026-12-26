#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 unknown0[8];
    u32 flags;
    s32 resourceC;
    s32 resource10;
    s32 resource14;
    s32 resource18;
    s32 resource1C;
    u8 tail[0x44];
} State;
extern State item_select_screens[];
extern s32 item_select_gui;
extern s32 gui_context_current_pal(void);
extern void ui_box_detach(s32, s32, s32, s32);
extern void item_select_release(void);
extern void asset_cache_release_handle(s32);
extern void ui_menu_enter_pending_page(s32);

void item_select_unload(void)
{
    s32 index = gui_context_current_pal();
    State *state = (State *)((u32)item_select_screens + (u32)index * 0x64);

    state->flags = 0;
    ui_box_detach(index, 0, item_select_gui, 0);
    item_select_release();
    if (state->resource10) {
        asset_cache_release_handle(state->resource10);
        state->resource10 = 0;
    }
    if (state->resourceC) {
        asset_cache_release_handle(state->resourceC);
        state->resourceC = 0;
    }
    if (state->resource14) {
        asset_cache_release_handle(state->resource14);
        state->resource14 = 0;
    }
    if (state->resource18) {
        asset_cache_release_handle(state->resource18);
        state->resource18 = 0;
    }
    if (state->resource1C) {
        asset_cache_release_handle(state->resource1C);
        state->resource1C = 0;
    }
    ui_menu_enter_pending_page(index);
}
