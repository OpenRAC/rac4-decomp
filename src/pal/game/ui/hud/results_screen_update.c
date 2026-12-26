#include "pal/menu_flow.h"
#include "pal/player_slots.h"
#include "pal/record_003D6498.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern s32 *hero_count_ptr;
extern u8 *local_hero_get_pal(s32);
extern void ui_player_set_lock_owner_pal(s32, s32, s32);
extern void results_screen_setup(void);
extern void results_screen_slide_intro_in(void);
extern void results_screen_slide_stats_up(void);
extern void results_screen_show_unlocks(void);
extern void results_screen_slide_stats_in(void);
extern void results_screen_slide_stat_panel_in(void);
extern void results_screen_count_stats(void);
extern void results_screen_slide_title_in(void);
extern void results_screen_reset_stat_rows(void);
extern void results_screen_wait_confirm(void);
extern void results_screen_slide_out(void);
extern void results_screen_show_rewards(void);
extern void results_screen_show_bonus_rewards(void);
extern void results_screen_close_panels(void);
extern void results_screen_wait_fade_in(void);
extern void gui_id_base_clear(u8 *);
extern void results_screen_check_skip(void);

// Calls `rumble_stop_hero` for each present player of `hero_list` and `ui_player_set_lock_owner_pal` for each
// entry counted by *`hero_count_ptr`; then, unless `results_screen_state`'s countdown (+0x7C) is running, runs
// the step for its state (+0) and finally `results_screen_check_skip`.
void results_screen_update(u8 *arg) {
    s32 i;
    u8 *p;

    for (i = 0, p = hero_list[0]; i < PAL_PLAYER_SLOT_COUNT; p = hero_list[++i]) {
        if (p != NULL) {
            rumble_stop_hero(i, *(u8 **)(p + 0x2F00));
        }
    }
    for (i = 0; i < *hero_count_ptr; i++) {
        *(s16 *)(local_hero_get_pal(i) + 0x3BA) = 5;
        ui_player_set_lock_owner_pal(i, 5, 2);
    }
    if (results_screen_state.timer != 0) {
        results_screen_state.timer--;
    } else {
        switch (results_screen_state.state) {
        case 0:
            results_screen_setup();
            results_screen_state.state = 1;
            break;
        case 1:
            results_screen_slide_intro_in();
            break;
        case 2:
            results_screen_slide_stats_up();
            break;
        case 3:
            results_screen_show_unlocks();
            break;
        case 4:
            results_screen_slide_stats_in();
            break;
        case 5:
            results_screen_slide_stat_panel_in();
            break;
        case 6:
            results_screen_count_stats();
            break;
        case 7:
            results_screen_slide_title_in();
            break;
        case 8:
            results_screen_reset_stat_rows();
            results_screen_state.state = 9;
            break;
        case 9:
            results_screen_wait_confirm();
            break;
        case 10:
            results_screen_slide_out();
            break;
        case 11:
            results_screen_show_rewards();
            break;
        case 12:
            results_screen_show_bonus_rewards();
            break;
        case 13:
            results_screen_close_panels();
            break;
        case 15:
            results_screen_wait_fade_in();
            break;
        case 16:
            gui_id_base_clear(arg);
            break;
        }
    }
    results_screen_check_skip();
}
