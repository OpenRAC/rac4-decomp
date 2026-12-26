/* `mp_join_by_name_request_prefix` as an array (gcc splits its address, lui hoisted to fp); `mp_request_retry_dialog_enabled` weak-defined here so ps2eeas keeps the $gp load. */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 mp_dns_resolve_host(void *, s32);
extern s32 mp_session_lookup_and_join(s32, u8, void *, s32);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32, s32, s32, f32);
extern s32 text_get(s32);
extern void libc_strcpy(void *, s32);
extern void func_L00_007321E0(void *);
extern s32 net_send_request_4_0a(void *);
extern void *mp_menu_manager;
extern s32 mp_session;
/* Keep the retail gp-relative load. The strong definition is in src/overlays/l00_multiplayer_menu/lobby/mp_account_delete_with_dialog.c. */
u8 mp_request_retry_dialog_enabled __attribute__((weak)) = 1;
extern u16 mp_join_by_name_request_prefix[];
extern u8 online_session_state[];

typedef struct {
    u16 name;
    u8 pad[0x4E];
} Reply;

/* Converts the input and sends it through `mp_session_lookup_and_join`; on success it also sends a network
   request naming the sender, and on failure it asks whether to retry. Shows another message when
   the input cannot be converted. Returns the last result. */
s32 mp_session_join_by_name(s32 arg0, s32 arg1) {
    s32 buf[4];
    Reply reply;
    void *context;
    s32 menu;
    s32 result;
    s32 done;
    s32 t;
    s32 r;
    u8 *p;

    context = mp_menu_manager;
    menu = *(s32 *)((u8 *)mp_session + 0x64);
    result = mp_dns_resolve_host(buf, arg0);
    if (result != 0) {
        p = online_session_state;
        do {
            result = mp_session_lookup_and_join(menu, p[0x261], buf, arg1);
            done = 1;
            if (result != 0) {
                reply.name = mp_join_by_name_request_prefix[0];
                libc_strcpy((u8 *)&reply + 0x15, *(s32 *)((u8 *)mp_session + 0x64));
                func_L00_007321E0(&reply);
                net_send_request_4_0a(&reply);
            } else if (mp_request_retry_dialog_enabled != 0) {
                t = text_get(0x2ED6);
                r = mp_menu_show_message_box(context, t, text_get(0x130E), 0x18, 0, 0, 0, 0.6f);
                if (r == 8) {
                    done = 0;
                }
            }
        } while (done == 0);
    } else {
        t = text_get(0x2ED6);
        mp_menu_show_message_box(context, t, text_get(0x11A3), 4, 0, 0, 0, 0.6f);
    }
    return result;
}
