#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 busy;
    u8 pad1[7];
    s32 request_time;
    u8 padC[4];
    s32 error_code;
    s32 first_error_code;
    u8 pad18[4];
    u8 in_wait_update;
    u8 pad1D[0x47];
    char *f64;
} Type1;

typedef struct {
    u16 message_id;
    u8 pad2[0x13];
    char f15[0x13];
    s32 player_id;
    s32 clan_id;
} Type2;

extern Type1 *mp_session;
extern u16 mp_clan_request_header[];
extern u8 online_session_state[];

extern char *libc_strcpy(char *, char *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern void net_forward_clan_find_by_id_reply(void);
extern s32 lobby_send_request_58(u8 *obj, s32 arg1, s32 arg2);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);

/* Looks up a clan by id for a player and waits for the reply. Returns the record at clan+0x240,
   or NULL on failure. */
u8 *mp_clan_find_by_id(u8 *clan, s32 player_id, s32 clan_id) {
    Type2 request;
    Type1 *menu;
    u8 *profile;
    s32 ok;
    char *name;

    menu = mp_session;
    name = menu->f64;
    request.message_id = mp_clan_request_header[0];
    libc_strcpy(request.f15, name);
    request.player_id = player_id;
    request.clan_id = clan_id;
    clan[0x23C] = 1;
    menu->busy = 1;
    menu->request_time = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(lobby_send_request_58((u8 *)&request, (s32)net_forward_clan_find_by_id_reply, 0));
    profile = online_session_state;
    ok = 1;
    while (clan[0x23C] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(profile + 0x2C4) != 0) {
            menu->error_code = 0x27;
            if (menu->first_error_code == 0) {
                menu->first_error_code = 0x27;
            }
            ok = 0;
            break;
        }
        menu->in_wait_update = 1;
        net_run_wait_update_callback();
        menu->in_wait_update = 0;
        if (net_request_check_timeout((u8 *)menu, 1) == 0) {
            ok = 0;
            break;
        }
    }
    menu->busy = 0;
    clan[0x23C] = 0;
    if (ok != 0 && *(s32 *)(clan + 0x258) != 0) {
        menu->error_code = 0x27;
        if (menu->first_error_code == 0) {
            menu->first_error_code = 0x27;
        }
        ok = 0;
    }
    return ok ? clan + 0x240 : NULL;
}
