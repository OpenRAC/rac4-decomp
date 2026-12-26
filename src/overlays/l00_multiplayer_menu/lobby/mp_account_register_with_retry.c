#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { u8 pad0[0x68]; s32 error_code; } Hdl;
typedef struct { u8 pad0[0x14]; s32 f14; u8 pad18[0x34 - 0x18]; Hdl *f34; } Obj;

extern s32 text_get(s32);
extern s32 mp_account_register(Hdl *, s32, s32);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32, s32, s32, f32);
extern void *mp_menu_manager;
extern Obj *mp_session;
extern u8 mp_request_retry_dialog_enabled;

/* Registers the online account, asking the player to retry while it fails, with a special
   message when the menu reports state 3 or the handle holds error -999. Returns the registration
   result. */
s32 mp_account_register_with_retry(s32 name, s32 password) {
    void *menu;
    Obj *obj;
    Hdl *hdl;
    s32 result;
    s32 done;
    s32 t;

    menu = mp_menu_manager;
    obj = mp_session;
    hdl = obj->f34;
    do {
        done = 1;
        result = mp_account_register(hdl, name, password);
        if (result == 0 && mp_request_retry_dialog_enabled != 0) {
            s32 timed_out = -999;

            if (hdl->error_code == timed_out) {
                mp_menu_show_message_box(menu, 0, text_get(0x12D4), 4, 0, 0, 0, 0.6f);
            } else {
                s32 state = obj->f14;
                obj->f14 = 0;
                if (state == 3) {
                    t = text_get(0x3114);
                    mp_menu_show_message_box(menu, t, text_get(0x3115), 4, 0, 0, 0, 0.6f);
                } else {
                    t = text_get(0x2ED6);
                    if (mp_menu_show_message_box(menu, t, text_get(0x12D2), 0x18, 0, 0, 0, 0.6f) == 8)
                        done = 0;
                }
            }
        }
    } while (done == 0);
    return result;
}
