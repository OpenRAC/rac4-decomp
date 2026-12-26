#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* C flags are the file defaults. */
extern s32 mp_message_type_register(s32 arg0, s32 arg1, s32 arg2);
extern void mp_message_type_allow_mode(s32 arg0, s32 arg1);
extern s32 match_results_handle_continue_notice[];
extern s32 match_results_handle_destination_notice[];
extern s32 D_00223400;
extern s32 match_results_destination_message_type;

/* Register the two player tables, then hand each of the two slots both tables. */
void match_results_menu_register_messages(void) {
    s32 i;

    i = 0;
    D_00223400 = mp_message_type_register((s32)match_results_handle_continue_notice, 0, 0);
    match_results_destination_message_type = mp_message_type_register((s32)match_results_handle_destination_notice, 0, 0);
    do {
        mp_message_type_allow_mode(D_00223400, i);
        mp_message_type_allow_mode(match_results_destination_message_type, i);
        i++;
    } while (i < 2);
}
