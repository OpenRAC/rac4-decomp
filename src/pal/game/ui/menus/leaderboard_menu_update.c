#include "common.h"
#include "object_record_lookup.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct {
    s32 phase, flags;
} State;
typedef struct {
    void (*callback)(s32);
} Hook;
extern u8 leaderboard_menus[];
extern s32 D_0021FCBC;
extern s32 gui_context_current_pal(void);
extern void message_stop_playback(void), gui_id_base_clear(void *), leaderboard_menu_handle_input(void), leaderboard_menu_fill_list(void), leaderboard_menu_update_highlight(void);
extern s32 ui_list_update(void *);

/* Per-frame update of the current player's leaderboard screen: runs its state and dirty bits,
   and on the first frame calls the hook found for record 0x26CA with the player's rank. */
void leaderboard_menu_update(void *object)
{
    State *state = (State *)((u32)leaderboard_menus + (u32)gui_context_current_pal() * 0x528);
    s32 phase = state->phase;
    const Hook *hook;
    switch (phase) {
    case 1:
        message_stop_playback();
        gui_id_base_clear(object);
        break;
    case 0:
        state->phase = 2;
        break;
    case 2:
        leaderboard_menu_handle_input();
        break;
    }
    if (state->flags & 1)
        leaderboard_menu_fill_list();
    ui_list_update((u8 *)state + 0x4BC);
    if (state->flags & 2)
        leaderboard_menu_update_highlight();
    if (phase == 0) {
        hook = class_vtable_get(0x26CA, 0, 4);
        if (hook && hook->callback)
            hook->callback(D_0021FCBC);
    }
}
