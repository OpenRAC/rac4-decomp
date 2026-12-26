#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { u8 f0; u8 hide_pending; u8 pad2[2]; s32 requested; s32 shown; s32 hidden; } OverlaySlot;
typedef struct { s32 f0; void (*show)(s32); void (*hide)(s32); } OverlayHandlers;

extern void ui_player_push_mode(s32 arg0, s32 arg1);
extern s32 ui_overlay_closing_screen_get(s32 index);
extern s32 ui_player_can_pause(s32 index);
extern s32 ui_player_wants_pause(s32 index);
extern void ui_overlays_hide_shown(s32 context);
extern void ui_menu_switch_page(s32 arg0, s32 arg1);
extern void gui_id_base_clear(s32 a0);
extern s32 gui_context_current(void);
extern s32 gui_set_next_screen(s32 arg0);
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern OverlayHandlers ui_overlay_handlers[];
extern s32 ui_snap_frames;
extern OverlaySlot ui_overlay_slots[];

/* Per-frame update of the current context's overlays: enters UI mode 2 when the player asks to
   pause, handles a pending hide-all, then runs the show or hide handler of each of 11 overlays
   whose requested bit changed. */
void ui_overlays_update(s32 arg0)
{
    s32 context = gui_context_current();
    OverlaySlot *slot = &ui_overlay_slots[context];
    s32 changed;
    s32 i;
    OverlayHandlers *overlay;

    if (context == 0 && ui_snap_frames > 0) {
        ui_snap_frames--;
    }
    if (ui_player_can_pause(context) && ui_player_wants_pause(context)) {
        if (is_online_game == 1) {
            ui_menu_switch_page(context, 1);
            ui_player_push_mode(context, 2);
        } else if (is_online_game != 0 || D_0021EDD8 != 1 || ui_player_can_pause(context == 0)) {
            ui_menu_switch_page(0, 1);
            ui_player_push_mode(0, 2);
        }
    }
    if (slot->hide_pending) {
        ui_overlays_hide_shown(context);
        gui_set_next_screen(ui_overlay_closing_screen_get(context));
        gui_id_base_clear(arg0);
        slot->hide_pending = 0;
        return;
    }
    if ((slot->shown & ~slot->hidden) == slot->requested) {
        return;
    }
    changed = slot->shown ^ slot->requested;
    overlay = ui_overlay_handlers;
    for (i = 0; i < 11; i++, overlay++) {
        s32 bit = 1 << i;
        if (changed & bit) {
            if (slot->requested & bit) {
                slot->shown |= bit;
                if (overlay->show) {
                    overlay->show(context);
                }
            } else if (!(slot->hidden & bit)) {
                slot->hidden |= bit;
                if (overlay->hide) {
                    overlay->hide(context);
                }
            }
        }
    }
}
