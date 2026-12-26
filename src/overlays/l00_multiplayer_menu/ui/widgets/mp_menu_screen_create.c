#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 mp_menu_heap_next = 0;
s32 mp_menu_heap_free = 0;

extern s32 func_15DB80(s32, s32);
extern char *mp_text_entry_screen_new(s32);
extern char *mp_six_button_screen_construct(s32);
extern char *mp_news_screen_construct(s32);
extern char *mp_player_list_screen_new(s32);
extern char *mp_challenges_screen_new(s32);
extern char *mp_clan_screen_new(s32);
extern char *mp_clan_message_screen_init(s32);
extern char *mp_clan_join_screen_init(s32);
extern char *mp_clan_leader_screen_init(s32);
extern char *mp_clan_invite_screen_init(s32);
extern char *mp_chat_screen_init(s32);
extern char *mp_button_prompt_screen_init(s32);
extern char *create_game_menu_construct(s32);
extern char *lobby_list_menu_construct(s32);
extern char *mp_sign_on_screen_construct(s32);
extern char *net_setup_menu_construct(s32);
extern char *game_list_menu_construct(s32);
extern char *game_details_menu_construct(s32);
extern char *player_picker_menu_construct(s32);
extern char *match_results_menu_construct(s32);
extern char *ignore_menu_construct(s32);
extern char *mp_keyboard_init(s32);
extern char *mp_game_options_init(s32);
extern char *mp_results_init(s32);
extern char *mp_join_init(s32);
extern char *mp_license_screen_construct(s32);
extern char *mp_list_popup_init(s32);
extern char *mp_start_menu_init(s32);
extern char *mp_main_menu_construct(s32);
extern char *mp_staging_construct(s32);
extern char *mp_player_details_construct(s32);
extern char *mp_profile_editor_construct(s32);
extern char *mp_profile_menu_construct(s32);
extern char *mp_players_menu_construct(s32);
extern char *mp_lobby_menu_construct(s32);
extern char *mp_game_info_menu_construct(s32);
extern char *mp_ladder_screen_construct(s32);
extern char *mp_four_toggle_screen_construct(s32);
extern char *mp_eight_toggle_screen_construct(s32);
extern char *mp_two_list_screen_construct(s32);

/* Allocates and constructs the menu screen object for the given screen id. */
char *mp_menu_screen_create(s32 manager, s32 screen_id) {
    char *p = 0;

    if (screen_id == 1) {
        p = mp_six_button_screen_construct(func_15DB80(0x27C, mp_menu_heap_next));
    } else if (screen_id == 2) {
        p = mp_news_screen_construct(func_15DB80(0x728, mp_menu_heap_next));
    } else if (screen_id == 3) {
        p = mp_player_list_screen_new(func_15DB80(0x2778, mp_menu_heap_next));
    } else if (screen_id == 4) {
        p = mp_challenges_screen_new(func_15DB80(0x1344, mp_menu_heap_next));
    } else if (screen_id == 5) {
        p = mp_clan_screen_new(func_15DB80(0x394, mp_menu_heap_next));
    } else if (screen_id == 6) {
        p = mp_clan_message_screen_init(func_15DB80(0x278, mp_menu_heap_next));
    } else if (screen_id == 7) {
        p = mp_clan_join_screen_init(func_15DB80(0x380, mp_menu_heap_next));
    } else if (screen_id == 8) {
        p = mp_clan_leader_screen_init(func_15DB80(0x47C, mp_menu_heap_next));
    } else if (screen_id == 9) {
        p = mp_clan_invite_screen_init(func_15DB80(0x474, mp_menu_heap_next));
    } else if (screen_id == 10) {
        p = mp_chat_screen_init(func_15DB80(0x2884, mp_menu_heap_next));
    } else if (screen_id == 11) {
        p = mp_button_prompt_screen_init(func_15DB80(0x26C, mp_menu_heap_next));
    } else if (screen_id == 12) {
        p = create_game_menu_construct(func_15DB80(0x750, mp_menu_heap_next));
    } else if (screen_id == 0) {
        p = lobby_list_menu_construct(func_15DB80(0x1130, mp_menu_heap_next));
    } else if (screen_id == 13) {
        p = mp_sign_on_screen_construct(func_15DB80(0x260, mp_menu_heap_next));
    } else if (screen_id == 14) {
        p = net_setup_menu_construct(func_15DB80(0x13B0, mp_menu_heap_next));
    } else if (screen_id == 15) {
        p = game_list_menu_construct(func_15DB80(0x1960, mp_menu_heap_next));
    } else if (screen_id == 16) {
        p = game_details_menu_construct(func_15DB80(0x320, mp_menu_heap_next));
    } else if (screen_id == 17) {
        p = player_picker_menu_construct(func_15DB80(0xE6C, mp_menu_heap_next));
    } else if (screen_id == 18) {
        p = match_results_menu_construct(func_15DB80(0x3C4, mp_menu_heap_next));
    } else if (screen_id == 19) {
        p = ignore_menu_construct(func_15DB80(0x370, mp_menu_heap_next));
    } else if (screen_id == 20) {
        p = mp_keyboard_init(func_15DB80(0x360, mp_menu_heap_next));
    } else if (screen_id == 21) {
        p = mp_license_screen_construct(func_15DB80(0x264, mp_menu_heap_next));
    } else if (screen_id == 22) {
        p = mp_list_popup_init(func_15DB80(0x678, mp_menu_heap_next));
    } else if (screen_id == 23) {
        p = mp_game_options_init(func_15DB80(0x2BC, mp_menu_heap_next));
    } else if (screen_id == 24) {
        p = mp_results_init(func_15DB80(0x504, mp_menu_heap_next));
    } else if (screen_id == 25) {
        p = mp_join_init(func_15DB80(0x29C, mp_menu_heap_next));
    } else if (screen_id == 26) {
        p = mp_start_menu_init(func_15DB80(0x264, mp_menu_heap_next));
    } else if (screen_id == 27) {
        p = mp_main_menu_construct(func_15DB80(0x2AEC, mp_menu_heap_next));
    } else if (screen_id == 28) {
        p = mp_staging_construct(func_15DB80(0x754, mp_menu_heap_next));
    } else if (screen_id == 29) {
        p = mp_player_details_construct(func_15DB80(0x298, mp_menu_heap_next));
    } else if (screen_id == 30) {
        p = mp_profile_editor_construct(func_15DB80(0x288, mp_menu_heap_next));
    } else if (screen_id == 31) {
        p = mp_profile_menu_construct(func_15DB80(0x2EC, mp_menu_heap_next));
    } else if (screen_id == 32) {
        p = mp_players_menu_construct(func_15DB80(0x26C, mp_menu_heap_next));
    } else if (screen_id == 33) {
        p = mp_lobby_menu_construct(func_15DB80(0x4BC, mp_menu_heap_next));
    } else if (screen_id == 34) {
        p = mp_game_info_menu_construct(func_15DB80(0x288, mp_menu_heap_next));
    } else if (screen_id == 35) {
        p = mp_two_list_screen_construct(func_15DB80(0x280, mp_menu_heap_next));
    } else if (screen_id == 36) {
        p = mp_ladder_screen_construct(func_15DB80(0xBCC8, mp_menu_heap_next));
    } else if (screen_id == 37) {
        p = mp_four_toggle_screen_construct(func_15DB80(0x278, mp_menu_heap_next));
    } else if (screen_id == 38) {
        p = mp_eight_toggle_screen_construct(func_15DB80(0x27C, mp_menu_heap_next));
    } else if (screen_id == 39) {
        p = mp_text_entry_screen_new(func_15DB80(0x364, mp_menu_heap_next));
    }

    if (p != 0) {
        *(s32 *)(p + 0x9C) = screen_id;
        mp_menu_heap_next = *(s32 *)(p + 0x244);
        mp_menu_heap_free -= *(s32 *)(p + 0x248);
    }
    return p;
}
