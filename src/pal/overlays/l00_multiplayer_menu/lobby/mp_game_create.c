#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"
#include "pal/menu_options.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 id, time;
} Timer;

typedef struct {
    u8 pad00[8];
    s32 handle;
    u8 pad0C[8];
    s32 f14;
    u8 pad18[8];
    s32 current, value, f28, mode;
    u8 pad30[12];
    s32 count;
    Timer timers[10];
    s32 id;
    u8 pad94[0x104];
    s32 option;
    u8 pad19C[0x40];
    char label[0x84];
    u8 f260;
    u8 pad261[2];
    u8 f263;
} Profile;

extern Profile online_session_state_pal;

typedef struct {
    u8 active;
    u8 pad01[7];
    s32 time;
    u8 pad0C[4];
    s32 error, previous;
    u8 pad18[4];
    u8 pumping;
    u8 pad1D[0x47];
    char *service;
} Session;

typedef struct {
    u16 code;
    u8 pad02[0x13];
    char service[0x13];
    s32 stamp, kind, value, option;
    u8 name[64], label[64];
    s32 fields[10];
    s32 mode;
    u8 padE4[4];
} Request;

extern u16 mp_game_request_header[];
extern u8 *match_setup_pal;
s32 mp_selected_game_mode = 0;
extern s32 mp_game_drain_queries(u8 *);
extern void net_kicked_ids_clear(void);
extern s32 mp_game_setting_index(s32);
extern s32 mp_game_setting_read_for_create(s32, const MenuOptionValues *);
extern void *libc_memset(void *, s32, s32);
extern s32 func_00146D10(void);
extern u32 libc_strlen(const char *);
extern void text_to_utf8_n_mp(s32, s32, s32);
extern char *libc_strcpy(char *, const char *);
extern s64 timer_get_ticks(void);
extern s64 func_0012FEB0(s64, s64);
extern void mp_game_create_reply(s32);
extern s32 net_send_request_4_2f(Request *, s32, s32);
extern void net_run_wait_update_callback(void);
extern s32 net_request_check_timeout(u8 *, s32);
extern void net_game_set_status(s32);
extern s32 net_game_set_world_id(void);
extern void net_game_report_init(char *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void net_request_game_report(void);
extern s32 net_connect_game(void);
extern s32 dme_get_time(s32, s32 *);
extern s32 net_request_game_report_pal(s32);
extern s32 mp_game_leave(u8 *);
extern void voice_timer_start_ntsc(s32);
extern void voice_set_team_channel(s32);

/* Submit the selected profile options and update the menu timers. */
s32 mp_game_create(u8 *state, MenuOptionValues *values, s32 mode, s32 count, s32 id)
{
    Request req;
    s32 handle;
    Session *session;
    s32 ok, i;
    char *service;

    ok = mp_game_drain_queries(state);
    if (!ok) return 0;
    net_kicked_ids_clear();
    state[3] = 0;
    state[0x11] = 0;
    session = mp_session_pal;
    service = session->service;
    mp_selected_game_mode = mp_game_setting_read_for_create(mp_game_setting_index(5), values);
    libc_memset(&req, 0, sizeof(req));
    req.stamp = func_00146D10();
    req.option = values->f148[9];
    req.mode = online_session_state_pal.f263 ? 4 : 0;
    text_to_utf8_n_mp((s32)req.name, (s32)values, libc_strlen((char *)values));
    text_to_utf8_n_mp((s32)req.label, (s32)((char *)values + 0x140), libc_strlen((char *)values + 0x140));
    req.fields[2] = values->f148[12];
    req.fields[3] = values->f148[13];
    req.fields[4] = values->f148[14];
    req.fields[5] = values->f148[15];
    req.fields[6] = values->f148[16];
    req.fields[7] = values->f148[17];
    req.fields[8] = values->f148[18];
    req.fields[9] = values->f148[19];
    req.value = values->f148[7];
    req.kind = values->f148[8];
    req.fields[0] = values->f148[10];
    req.fields[1] = values->f148[11];
    libc_strcpy(req.service, service);
    req.code = mp_game_request_header[0];
    state[1] = 1;
    session->active = 1;
    session->time = func_0012FEB0(timer_get_ticks(), 0x24000);
    if (net_send_request_4_2f(&req, (s32)mp_game_create_reply, 0)) {
        state[1] = 0;
        session->error = 50;
        if (!session->previous) session->previous = 50;
        return 0;
    }
    while (state[1]) {
        session->pumping = 1;
        net_run_wait_update_callback();
        session->pumping = 0;
        if (!net_request_check_timeout((u8 *)session, 1)) {
            ok = 0;
            break;
        }
    }
    session->active = 0;
    state[1] = 0;
    if (session->error) ok = 0;
    session->error = 0;
    if (ok) {
        net_game_set_status(1);
        ok = mp_game_join(state, net_game_set_world_id(), (char *)values + 0x140, mode, req.mode, 0, -1);
        if (ok) {
            net_game_report_init((char *)values, values->f148[8], values->f148[7], values->f148[9],
                          values->f148[10], values->f148[11], values->f148[12], values->f148[13],
                          values->f148[14], values->f148[15], values->f148[16], values->f148[17],
                          values->f148[18], values->f148[19]);
            net_request_game_report();
            online_session_state_pal.current = online_session_state_pal.f14;
            online_session_state_pal.value = values->f148[7];
            online_session_state_pal.mode = mode;
            online_session_state_pal.option = mp_game_setting_read_for_create(mp_game_setting_index(3), values);
            online_session_state_pal.count = count;
            for (i = 0; i < count; i++) {
                online_session_state_pal.timers[i].id = id;
                online_session_state_pal.timers[i].time = (s32)func_0012FEB0(timer_get_ticks(), 0x24000) + 10000;
            }
            online_session_state_pal.id = id;
            libc_strcpy(online_session_state_pal.label, (char *)values + 0x140);
            if (match_setup_pal) *(u16 *)(match_setup_pal + 0x1A4) = *(u16 *)&online_session_state_pal.option;
        }
    }
    if (ok && online_session_state_pal.f260 && net_connect_game()) ok = 0;
    if (ok) {
        dme_get_time(online_session_state_pal.handle, &handle);
        ok = net_request_game_report_pal(handle);
    }
    if (!ok) mp_game_leave(state);
    else {
        voice_timer_start_ntsc(6);
        voice_set_team_channel(1);
    }
    return ok;
}
