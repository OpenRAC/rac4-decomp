#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void *squad_item_get_def(s32);
extern void func_00498C98(void *arg0);
extern s32 item_select_get_level_icon();
extern s32 item_select_get_slot_item(s32);
extern s32 func_004CCFD8(s32);
extern s32 gui_context_current(void);
extern void *weapon_def_get(s32, s32);
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern u8 item_select_screens_short[];

/* Looks up a per-slot value for kind arg0 from one of several tables. */
s32 func_004CC8A8(s32 arg0) {
    s32 buf[6];
    u8 *rec;

    rec = item_select_screens_short + gui_context_current() * 100;
    if (arg0 == 8) {
        buf[0] = 5;
        buf[1] = *(s32 *)(rec + 0x38);
        func_00498C98(buf);
        return buf[2];
    }
    if (arg0 == 9) {
        return item_select_get_level_icon();
    }
    if ((is_online_game != 0 || D_0021EDD8 != 1) && arg0 < 8) {
        return *(s16 *)((u8 *)squad_item_get_def(item_select_get_slot_item(arg0)) + 8);
    }
    return *(u16 *)((u8 *)weapon_def_get(func_004CCFD8(arg0), 0) + 0x36);
}
