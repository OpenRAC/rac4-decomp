#include "request_status.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Ctx {
    u8 busy;
    u8 pad1[7];
    s32 request_time;
    u8 padC[4];
    s32 error_code;
    s32 first_error_code;
    u8 pad18[4];
    u8 in_wait_update;
    u8 pad1D[0x47];
    char *x64;
} Ctx;

typedef struct Req {
    u16 message_id;
    u8 pad2[0x13];
    char x15[0x13];
    s32 clan_message_id;
    char text[0xC8];
} Req;

#include "pal/l00_request_template.h"
extern u8 mp_clan_edit_message_callback[];

void libc_strcpy(void *, void *);
void text_to_utf8_n_mp_pal(char *dst, char *src, s32 n);
s64 timer_get_ticks(void);
long func_0012FEB0(s64, long);
s32 net_send_request_1_70(void *, void *, s32);
void net_run_wait_update_callback_pal(void);
s32 net_request_check_timeout_pal(Ctx *c, s32 a);
s32 mp_clan_request_messages(u8 *p);

/* Replaces the text of an existing clan message and waits for the reply, then requests the
   message list again. Returns 0 on failure. */
s32 mp_clan_edit_message(u8 *clan, s32 message_id, char *text) {
    Req request;
    Ctx *menu;
    u8 *g;
    s32 ok;
    s32 v;
    char *name;

    menu = mp_session_pal;
    name = menu->x64;
    request.message_id = mp_clan_request_header[0];
    libc_strcpy(request.x15, name);
    request.clan_message_id = message_id;
    text_to_utf8_n_mp_pal(request.text, text, 0xC8);
    clan[0x80] = 1;
    menu->busy = 1;
    menu->request_time = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_70(&request, mp_clan_edit_message_callback, 0));
    g = (u8 *)&online_session_state_pal;
    ok = 1;
    while (clan[0x80] != 0) {
        if (net_set_last_result_pal() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            menu->error_code = 0x1E;
            if (menu->first_error_code == 0) {
                menu->first_error_code = 0x1E;
            }
            ok = 0;
            break;
        }
        menu->in_wait_update = 1;
        net_run_wait_update_callback_pal();
        menu->in_wait_update = 0;
        if (net_request_check_timeout_pal(menu, 1) == 0) {
            ok = 0;
            break;
        }
    }
    menu->busy = 0;
    clan[0x80] = 0;
    if (ok != 0) {
        v = *(s32 *)(clan + 0x84);
        if (v == -0x3DE) {
            v = 0x23;
        } else if (v != 0) {
            v = 0x1E;
        } else {
            goto skip;
        }
        menu->error_code = v;
        if (menu->first_error_code == 0) {
            menu->first_error_code = v;
        }
        ok = 0;
    skip:
        if (ok != 0 && clan[0x408] != 0 && clan[0x410] == 0) {
            ok = mp_clan_request_messages(clan);
        }
    }
    return ok;
}
