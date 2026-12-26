#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void ui_player_set_lock_owner(s32 i, s32 a, s32 b);
extern void results_screen_slide_intro_in(void);
extern void results_screen_slide_stats_up(void);
extern void results_screen_show_unlocks(void);
extern void results_screen_slide_stats_in(void);
extern void results_screen_slide_stat_panel_in(void);
extern void results_screen_count_stats(void);
extern void results_screen_slide_title_in(void);
extern void results_screen_wait_confirm(void);
extern void results_screen_slide_out(void);
extern void results_screen_show_rewards(void);
extern void results_screen_show_bonus_rewards(void);
extern void results_screen_close_panels(void);
extern void results_screen_wait_fade_in();
extern void results_screen_reset_stat_rows(void);
extern void results_screen_setup(void);
extern void results_screen_check_skip(void);
extern void gui_id_base_clear(s32 *a0);
extern void *local_hero_get(s32 arg0);
extern s32 *hero_count_ptr;
extern s32 results_screen_state[];

/* Per-frame update of the results screen: keeps every player's UI locked, waits out the delay
   timer and runs the handler of the current step. */
void results_screen_update(s32 *descriptor) {
    s32 i;

    for (i = 0; i < *hero_count_ptr; i++) {
        *(s16 *)((u8 *)local_hero_get(i) + 0x3BA) = 5;
        ui_player_set_lock_owner(i, 5, 2);
    }
    if (results_screen_state[31] != 0) {
        results_screen_state[31]--;
    } else {
        switch (results_screen_state[0]) {
        case 0:
            results_screen_setup();
            results_screen_state[0] = 1;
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
            results_screen_state[0] = 9;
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
            gui_id_base_clear(descriptor);
            break;
        }
    }
    results_screen_check_skip();
}
