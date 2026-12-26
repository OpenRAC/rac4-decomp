#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_L00_005C9F50(s32 arg0);
extern s32 mp_dns_resolve_host(void *arg0, s32 arg1);
extern s32 mp_menu_show_message_box(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7);
extern s32 mp_session_connect_server(s32 arg0, void *arg1, s32 arg2);
extern void *mp_menu_manager;
extern s32 mp_session;
extern u8 mp_request_retry_dialog_enabled;

/* Converts the input, sends it through `mp_session_connect_server` and asks in a message box whether to
   retry while that fails. Shows another message when the input cannot be converted. Returns the
   last result. */
s32 mp_session_connect_by_name(s32 arg0, s32 arg1) {
    s32 buf[4];
    void *s3;
    s32 s4;
    s32 result;
    s32 done;
    s32 t;
    s32 r;

    s3 = mp_menu_manager;
    s4 = *(s32 *)((u8 *)mp_session + 0x64);
    result = mp_dns_resolve_host(buf, arg0);
    if (result != 0) {
        do {
            done = 1;
            result = mp_session_connect_server(s4, buf, arg1);
            if (result == 0 && mp_request_retry_dialog_enabled != 0) {
                t = func_L00_005C9F50(0x2ED6);
                r = mp_menu_show_message_box(s3, t, func_L00_005C9F50(0x130E), 0x18, 0, 0, 0, 0.6f);
                if (r == 8) {
                    done = 0;
                }
            }
        } while (done == 0);
    } else {
        t = func_L00_005C9F50(0x2ED6);
        mp_menu_show_message_box(s3, t, func_L00_005C9F50(0x118F), 4, 0, 0, 0, 0.6f);
    }
    return result;
}
