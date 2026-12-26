#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_menu_play_sound(s32 identifier);
extern u8 *mp_menu_manager;
extern u8 *mp_session;

// Update a menu state: drop the pending flag at +0x274 when the object at +0x108 is not ready, and set a state code at +0x118 in those cases or when +0x0 of the table is -1. Returns whether a change was made.
s32 mp_clan_message_screen_check_forced_exit(u8 *arg0) {
    s32 ret = 0;
    u8 *table = *(u8 **)(mp_session + 0x3C);
    u8 *sel;
    u8 *obj;

    if (arg0[0x274] != 0) {
        obj = *(u8 **)(mp_menu_manager + 0x108);
        sel = 0;
        if (obj != 0) {
            if (obj[0xA8] == 1) {
                sel = obj;
            }
        }
        if (sel == 0) {
            arg0[0x274] = 0;
            ret = 1;
            *(s32 *)(mp_menu_manager + 0x118) = 0x1B;
        }
    }
    if (table[0x30] == 0) {
        if (*(s32 *)table == -1) {
            mp_menu_play_sound(0x3B);
            *(s32 *)(mp_menu_manager + 0x118) = 7;
            ret = 1;
        }
    }
    return ret;
}
