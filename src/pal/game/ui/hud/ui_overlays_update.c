#include "pal/context_entries.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct ContextState {
    u8 active;
    u8 reset;
    u8 unknown2[2];
    u32 wanted;
    u32 enabled;
    u32 retiring;
} ContextState;

extern s32 D_00221680;
extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 gui_context_current_pal(void);
extern s32 ui_player_can_pause(s32 context);
extern s32 ui_player_wants_pause(s32 context);
extern void ui_menu_switch_page(s32 context, s32 state);
extern void ui_player_push_mode(s32 context, s32 state);
extern void ui_overlays_hide_shown(s32 context);
extern u32 ui_overlay_closing_screen_get(s32 context);
extern s32 gui_set_next_screen(u32 handle);
extern void gui_id_base_clear(s32 *group);

/* Per-frame update of the current context's overlays: enters UI mode 2 when the player asks to
   pause, handles a pending hide-all, then runs the show or hide handler of each of 11 overlays
   whose requested bit changed. */
void ui_overlays_update(s32 *group)
{
    s32 context = gui_context_current_pal();
    ContextState *state = (ContextState *)((u32)ui_overlay_slots + ((u32)context << 4));
    s32 i;
    ContextEntry *entry;
    u32 changed;

    if (context == 0 && D_00221680 > 0)
        --D_00221680;
    if (ui_player_can_pause(context)) {
        if (ui_player_wants_pause(context)) {
            if (is_online_game == 1) {
                ui_menu_switch_page(context, 1);
                ui_player_push_mode(context, 2);
            } else if (is_online_game != 0 || D_0021EE58 != 1 ||
                       ui_player_can_pause(context == 0)) {
                ui_menu_switch_page(0, 1);
                ui_player_push_mode(0, 2);
            }
        }
    }
    if (state->reset) {
        ui_overlays_hide_shown(context);
        gui_set_next_screen(ui_overlay_closing_screen_get(context));
        gui_id_base_clear(group);
        state->reset = 0;
    } else if ((state->enabled & ~state->retiring) != state->wanted) {
        changed = state->enabled ^ state->wanted;
        for (i = 0, entry = ui_overlay_handlers; i < 11; ++i, ++entry) {
            u32 bit = 1U << i;
            if (changed & bit) {
                if (state->wanted & bit) {
                    state->enabled |= bit;
                    if (entry->enable)
                        entry->enable(context);
                } else if (!(state->retiring & bit)) {
                    state->retiring |= bit;
                    if (entry->disable)
                        entry->disable(context);
                }
            }
        }
    }
}
