#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void net_update(void);
extern void usb_keyboard_poll(void);
extern void gui_manager_update_sources_level(void);
extern void func_L00_0061E1C0(s32);
extern void func_L00_0066B1A8();
extern void mp_lobby_update_requests(s32);
extern void *mp_menu_manager;
extern s32 mp_session;

/* runs the setup calls, then calls the method at 0x138 of the object at 0x58 of `mp_menu_manager` when it is set */
void mp_menu_update_frame(void) {
    void *var_a0;

    net_update();
    usb_keyboard_poll();
    gui_manager_update_sources_level();
    func_L00_0061E1C0(4);
    func_L00_0061E1C0(0);
    func_L00_0066B1A8();
    if (mp_session == 0) {
        var_a0 = mp_menu_manager;
    } else {
        mp_lobby_update_requests(mp_session);
        var_a0 = mp_menu_manager;
    }
    if (var_a0 != NULL) {
        (*(void (**)(void *))((u8 *)*(void **)((u8 *)var_a0 + 0x58) + 0x138))(var_a0);
    }
}
