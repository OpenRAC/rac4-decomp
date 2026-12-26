/* cflags: -O1 -G8 -fschedule-insns -fschedule-insns2 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void mp_screen_setup_frame(void *, s32, u32);
extern void mp_screen_start_widgets(void *);
extern s32 func_L00_005C9F50(s32);
extern void mp_game_setting_override_remove(void *, s32);
extern void mp_game_list_sync_filters(void *);
extern void mp_game_list_compare_names(void);
extern void mp_game_list_set_compare(s32, void (*)(void));
extern s32 mp_game_list_request_refresh(s32);
extern char mp_lobby_list_empty_label[], str_initializing[];
extern u8 *mp_session_l00;

#define child(offset) (*(u8 **)(menu + (offset)))
#define menu_mode(offset, mode) \
    obj = child(offset); \
    (*(void (**)(u8 *, s32, s32))(*(u8 **)(obj + 0x58) + 0x20))(obj, mode, 0)

/* Opens the lobby list screen: sets the widget states, rebuilds its member at 0xCC8, registers
   the list callback and requests a new list, and resets the paging counters. */
void lobby_list_menu_open(u8 *menu) {
    u8 *obj;
    u8 *vt;
    s32 text;
    s32 i = 0;
    void *items = menu + 0xCC8;
    s32 game_list;

    mp_screen_setup_frame(menu, 0x21, 0xFFFFFFFF);
    mp_screen_start_widgets(menu);

    obj = child(0xFC);
    (*(void (**)(u8 *, const char *))(*(u8 **)(obj + 0x58) + 0xE8))(obj, mp_lobby_list_empty_label);
    vt = *(u8 **)(child(0x104) + 0x58);
    text = func_L00_005C9F50(0xCD5);
    (*(void (**)(u8 *, s32))(vt + 0xE8))(child(0x104), text);

    menu_mode(0xB0, 1);
    menu_mode(0xB4, 1);
    menu_mode(0xB8, 1);
    menu_mode(0xBC, 1);
    menu_mode(0xC0, 1);
    menu_mode(0xC4, 1);
    menu_mode(0xC8, 1);
    menu_mode(0xCC, 1);
    menu_mode(0xD0, 1);
    menu_mode(0xD4, 1);
    menu_mode(0xD8, 1);
    menu_mode(0xDC, 1);
    menu_mode(0xE0, 1);
    menu_mode(0xE4, 1);
    menu_mode(0xE8, 1);
    menu_mode(0xEC, 1);
    menu_mode(0xF0, 1);
    menu_mode(0xF4, 1);
    menu_mode(0xF8, 1);
    menu_mode(0xFC, 2);
    obj = child(0x100);
    (*(void (**)(u8 *, s32))(*(u8 **)(obj + 0x58) + 0x54))(obj, 0);
    obj = child(0x100);
    (*(void (**)(u8 *, const char *))(*(u8 **)(obj + 0x58) + 0xE8))(obj, str_initializing);
    menu_mode(0x100, 2);
    menu_mode(0x104, 2);

    for (; i < 0x46; ++i) {
        mp_game_setting_override_remove(menu + 0xCC8, i);
    }
    mp_game_list_sync_filters(items);

    game_list = mp_session_l00 != 0 ? *(s32 *)(mp_session_l00 + 0x44) : 0;
    mp_game_list_set_compare(game_list, mp_game_list_compare_names);
    mp_game_list_request_refresh(game_list);
    menu[0x274] = 0;
    menu[0x112C] = 0;
    *(s32 *)(menu + 0xCBC) = 0;
    *(s32 *)(menu + 0xCC0) = 0;
    *(s32 *)(menu + 0xCC4) = 0;
}
