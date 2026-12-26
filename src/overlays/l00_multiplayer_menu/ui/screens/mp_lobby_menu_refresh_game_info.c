#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern char *libc_strcpy(char *, char *);
extern s32 libc_strlen(u8 *);
extern char *libc_strncpy(char *, char *, s32);
extern void net_game_report_set_from_info(char *arg0);
extern s32 func_005C17B0(void *, void *, s32);
extern s32 func_0070C410(s32);
extern void func_0070C990(void *, void *);
extern int *mp_game_settings_construct(int *arg0);
extern void mp_game_settings_destructor(int *arg0, int arg1);
extern s32 mp_game_setting_value_get(s32 *a0, s32 a1);
extern void mp_game_settings_load_from_game_info(s32 object, s32 source);
extern s32 mp_map_name_for_level(s32);
extern s32 mp_game_type_name(s32);
extern u8 *mp_game_get_info(u8 *arg0, s32 arg1);
extern u8 mp_lobby_screen_empty_label[];
extern s32 mp_session;
extern u8 online_session_state_short[];
extern char mp_current_game_name[];
extern s32 match_setup;

typedef struct { u8 b[0x1A0]; } Blk1A0;

/* Refreshes the lobby's game info from the host's game settings: map, mode, the team and option
   flags and the game name. Blanks the three texts when the settings are not available. */
void mp_lobby_menu_refresh_game_info(u8 *page) {
    u8 settings[0x470];
    char game_name[0x10];
    char display_name[0x20];
    s32 have_settings;
    s32 len;
    s32 v;
    u8 *obj;
    u8 *p;
    u8 *o;
    u8 *s0v;

    if (page[0x261] != 0 || match_setup != 0) {
        have_settings = 0;
        mp_game_settings_construct((int *)settings);
        if (online_session_state_short[0x250] == 0) {
            page[0x261] = 1;
            obj = mp_game_get_info(*(u8 **)(mp_session + 0x48), *(s32 *)(online_session_state_short + 0x124));
            if (obj != NULL && *(s32 *)(obj + 0x18) == 0) {
                *(Blk1A0 *)(online_session_state_short + 0x2E0) = *(Blk1A0 *)obj;
                if (online_session_state_short[0x250] == 0) {
                    net_game_report_set_from_info((char *)(online_session_state_short + 0x2E0));
                }
                have_settings = 1;
                libc_strncpy(game_name, (char *)(obj + 0x134), 0x10);
                game_name[0xF] = 0;
                mp_game_settings_load_from_game_info((s32)settings, (s32)obj);
            }
            page[0x261] = 0;
        } else {
            func_0070C990(settings, online_session_state_short + 0x490);
            have_settings = 1;
            libc_strncpy(game_name, (char *)(online_session_state_short + 0x498), 0x10);
            game_name[0xF] = 0;
        }
        if (have_settings != 0) {
            v = mp_game_setting_value_get((s32 *)settings, func_0070C410(3));
            s0v = *(u8 **)(*(u8 **)(page + 0xBC) + 0x58);
            (*(void (**)(u8 *, s32))(s0v + 0xE8))(*(u8 **)(page + 0xBC), mp_map_name_for_level(v));
            v = mp_game_setting_value_get((s32 *)settings, func_0070C410(5));
            *(s32 *)(page + 0x264) = v;
            s0v = *(u8 **)(*(u8 **)(page + 0xC0) + 0x58);
            (*(void (**)(u8 *, s32))(s0v + 0xE8))(*(u8 **)(page + 0xC0), mp_game_type_name(v));
            page[0x298] = (mp_game_setting_value_get((s32 *)settings, func_0070C410(0x3A)) == 1);
            if (page[0x298] != 0 && *(u8 *)(*(u8 **)(mp_session + 0x3C) + 0x30) != 0) {
                page[0x299] = 1;
            }
            if (mp_game_setting_value_get((s32 *)settings, func_0070C410(0x36)) != 0) {
                page[0x263] = 1;
            }
            len = libc_strlen((u8 *)game_name);
            p = (u8 *)game_name + (len - 1);
            while ((u32)game_name < (u32)p && *p == 0x20) {
                p--;
            }
            p[1] = 0;
            len = libc_strlen((u8 *)game_name);
            func_005C17B0(display_name, game_name, len);
            (*(void (**)(u8 *, u8 *))(*(u8 **)(*(u8 **)(page + 0xB8) + 0x58) + 0xE8))(*(u8 **)(page + 0xB8), (u8 *)display_name);
            libc_strcpy(mp_current_game_name, game_name);
            page[0x262] = 1;
        } else {
            o = *(u8 **)(page + 0xB8);
            (*(void (**)(u8 *, u8 *))(*(u8 **)(o + 0x58) + 0xE8))(o, mp_lobby_screen_empty_label);
            o = *(u8 **)(page + 0xBC);
            (*(void (**)(u8 *, u8 *))(*(u8 **)(o + 0x58) + 0xE8))(o, mp_lobby_screen_empty_label);
            o = *(u8 **)(page + 0xC0);
            (*(void (**)(u8 *, u8 *))(*(u8 **)(o + 0x58) + 0xE8))(o, mp_lobby_screen_empty_label);
        }
        mp_game_settings_destructor((int *)settings, 2);
    }
}
