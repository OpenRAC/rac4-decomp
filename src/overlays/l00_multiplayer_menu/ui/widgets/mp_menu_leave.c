#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 net_set_wait_begin_callback(s32 a0);
extern s32 net_set_wait_update_callback(s32 a0);
extern void func_L00_005C4AC0(s32, s32, s32);
extern s32 mp_menu_shutdown(void);
extern void mp_keyboard_polling_stop(void);
extern void mp_settings_store(void);
extern s32 queued_game_state;
extern void *mp_menu_manager;

/* runs the setup calls, then either calls `mp_menu_shutdown` for modes 15 and 6 or clears 0x108 of `mp_menu_manager` */
void mp_menu_leave(void) {
    void *object;

    mp_settings_store();
    mp_keyboard_polling_stop();
    func_L00_005C4AC0(0, 0, 0);
    if (queued_game_state == 0xF || queued_game_state == 6) {
        mp_menu_shutdown();
    } else {
        object = mp_menu_manager;
        if (object != 0) {
            *(s32 *)((u8 *)object + 0x108) = 0;
        }
    }
    net_set_wait_begin_callback(0);
    net_set_wait_update_callback(0);
}
