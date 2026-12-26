#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_player_apply_pending_mode(s32);
extern void gui_id_base_clear(s32 *a0);
extern s32 gui_context_current(void);
extern u8 ui_overlay_slots_short[];

/* Look up entry idx of `ui_overlay_slots_short` (16 bytes each); if its word at +8 is zero, call `ui_player_apply_pending_mode` with idx and `gui_id_base_clear` with arg0. */
void ui_overlays_closing_update(s32 arg0) {
    s32 idx;
    s32 *e;

    idx = gui_context_current();
    e = (s32 *)(ui_overlay_slots_short + idx * 16);
    if (e[2] == 0) {
        ui_player_apply_pending_mode(idx);
        gui_id_base_clear((s32 *)arg0);
    }
}
