#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_strlen(u8 *);
extern char *libc_strncpy(char *, char *, s32);
extern s32 mp_menu_show_text_entry(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, s32);
extern s32 mp_screen_input_selected_widget(void *, s32);
extern s32 mp_clan_message_screen_check_forced_exit(u8 *);
extern void mp_clan_message_screen_refresh(u8 *);
extern s32 mp_clan_post_message(u8 *, s32);
extern s32 mp_clan_edit_message(u8 *, s32, u8 *);
extern s64 mp_clan_delete_message(u8 *, s32);

extern u8 *mp_menu_manager;
extern u8 mp_clan_message_entry_title[];
extern u8 *mp_session;

// Handle the menu input and apply the resulting text action once.
s32 mp_clan_message_screen_update(u8 *arg0, s32 arg1) {
    u8 *table = *(u8 **)(mp_session + 0x3C);
    u8 *obj;
    char text[0xC8];

    if (mp_clan_message_screen_check_forced_exit(arg0) != 0) {
        return 1;
    }
    mp_clan_message_screen_refresh(arg0);
    if (mp_screen_input_selected_widget(arg0, arg1) != 0) {
        return 1;
    }
    if (table[0x30] == 0 || arg0[0x264] != 0 || arg1 != 6) {
        return 0;
    }

    obj = *(u8 **)(arg0 + 0xB8);
    if (*(s32 *)(obj + 4) == 3) {
        text[0] = 0;
    } else {
        char *(*getText)(u8 *) = *(char *(**)(u8 *))(*(u8 **)(obj + 0x58) + 0xF4);

        libc_strncpy(text, getText(obj), sizeof(text));
        text[sizeof(text) - 1] = 0;
        if (*(s32 *)(arg0 + 0x26C) < 0) {
            text[0] = 0;
        }
    }

    {
        u8 *state = mp_menu_manager;
        if (mp_menu_show_text_entry(state, mp_clan_message_entry_title, (u8 *)text, 0, sizeof(text), 0, 0, 0, 1) != 2) {
            if (libc_strlen((u8 *)text) == 0) {
                mp_clan_delete_message(table, *(s32 *)(arg0 + 0x26C));
            } else if (*(s32 *)(arg0 + 0x26C) > 0) {
                mp_clan_edit_message(table, *(s32 *)(arg0 + 0x26C), (u8 *)text);
            } else {
                mp_clan_post_message(table, (s32)text);
            }
        }
    }
    arg0[0x264] = 1;
    return 1;
}
