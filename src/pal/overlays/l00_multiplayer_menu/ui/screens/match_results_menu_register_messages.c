#include "common.h"
#include "pal/request_761c88.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 mp_message_type_register_pal(s32, s32, s32);
extern void mp_message_type_allow_mode_pal(s32, s32);
extern s32 match_results_handle_continue_notice(void);
extern s32 match_results_handle_destination_notice(s32, PalRequest761C88 *);
extern s32 D_00223500;
extern s32 match_results_destination_message_type;

/* Register the two roster callbacks and run each once for both slots. */
void match_results_menu_register_messages(void) {
    s32 i;

    D_00223500 = mp_message_type_register_pal((s32)match_results_handle_continue_notice, 0, 0);
    match_results_destination_message_type = mp_message_type_register_pal((s32)match_results_handle_destination_notice, 0, 0);
    for (i = 0; i < 2; i++) {
        mp_message_type_allow_mode_pal(D_00223500, i);
        mp_message_type_allow_mode_pal(match_results_destination_message_type, i);
    }
}
