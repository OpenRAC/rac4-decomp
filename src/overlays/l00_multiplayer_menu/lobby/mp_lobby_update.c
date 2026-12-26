/* cflags: -mvu0-use-vf0-vf11 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 player_id;
    u8 has_headset;
    s32 local_players;
    s32 fC;
    u8 pad10[0x10];
    s32 f20;
    s32 f24;
    s32 f28;
} PlayerSlot;

typedef struct {
    u8 pad0[0xA8];
    u8 visible;
} ConfirmationPanel;

typedef struct {
    u8 pad0[0x108];
    ConfirmationPanel *panel;
    u8 pad10C[0xC];
    s32 pending_state;
} Context;

typedef struct {
    u8 pad0[0x11E];
    u8 f11E;
} Info;

typedef struct {
    u8 pad0[0x34];
    s32 *local_player;
    u8 pad38[0x2C];
    Info *f64;
} Session;

typedef s32 (*DialogPredicate)(void);

extern Context *mp_menu_manager;
extern Session *mp_session;
extern PlayerSlot mp_lobby_slots[];
extern s32 online_session_state[];
extern s32 mp_lobby_slot_values[];
extern u8 mp_lobby_dropped_names[][0xF];
extern char str_none_3[];
extern char str_pms_idle_m_status_attempts_left[];
extern char str_pms_waiting_m_status_attempts_left[];
u8 mp_lobby_update_running __attribute__((weak)) = 0;
s32 mp_lobby_destination_kind __attribute__((weak)) = 0;

extern void mp_lobby_refresh_deadline_poll(void);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void dme_my_index(s32 *, s32);
extern s32 mp_lobby_send_state(s32);
extern s32 mp_lobby_drop_player(s32, u8 *);
extern s32 mp_lobby_host_time_is_set(void);
extern void mp_lobby_host_time_stamp(void);
extern s32 mp_lobby_host_timed_out(void);
extern const char *text_get(s32);
extern s32 mp_lobby_must_abort(void);
extern s32 mp_menu_show_message_box(void *, const char *, const char *, s32, DialogPredicate, s32, f32, s32);
extern s32 mp_lobby_leave(s32);
extern s32 voice_headset_is_open(void);
extern s32 libc_sprintf(char *, const char *, ...);

static __inline__ s32 valid(s32 id) {
    if (id != -1) {
        return 1;
    }
    return 0;
}

static __inline__ u8 is_host(s32 id) {
    u8 result;

    return result = id != -1 && id == mp_lobby_slots[0].player_id;
}

/* The context's panel while it is on the screen, else none. */
static __inline__ ConfirmationPanel *shown_panel(Context *context) {
    if (context->panel && context->panel->visible == 1) {
        return context->panel;
    }
    return NULL;
}

/* Runs the lobby each frame: the host times out silent players and shows their names, others watch the host's replies. */
void mp_lobby_update(void) {
    char text[0x100];
    Session *session = mp_session;
    Context *context = mp_menu_manager;
    Info *info = session->f64;
    s32 i;
    s32 n;

    mp_lobby_update_running = 1;
    if (info->f11E) {
        s32 *owner = session->local_player;

        if (valid(mp_lobby_slots[0].player_id)) {
            s32 now;

            mp_lobby_refresh_deadline_poll();
            now = func_0012FEB0(timer_get_ticks(), 0x24000);
            if (is_host(*mp_session->local_player)) {
                mp_lobby_slots[0].fC = -1;
                if (mp_lobby_destination_kind == 1) {
                    dme_my_index(&mp_lobby_slots[0].fC, online_session_state[3]);
                }
                mp_lobby_slot_values[0] = mp_lobby_slots[0].fC;
                for (i = 1; i < 5; i++) {
                    mp_lobby_slot_values[i] = mp_lobby_slots[i].fC;
                    if (mp_lobby_slots[i].player_id != -1) {
                        char *message = str_none_3;
                        s32 drop = 0;

                        if (mp_lobby_slots[i].f20 == 0) {
                            if ((now - mp_lobby_slots[i].f24 >= 0x7D1 || mp_lobby_slots[i].f24 == -1) &&
                                mp_lobby_send_state(mp_lobby_slots[i].player_id) == 0 && mp_lobby_slots[i].f28 == 0) {
                                drop = 1;
                                message = str_pms_idle_m_status_attempts_left;
                            }
                        } else if (mp_lobby_slots[i].f20 == 1) {
                            if (now - mp_lobby_slots[i].f24 >= 0x1F41) {
                                if (!shown_panel(context)) {
                                    if (--mp_lobby_slots[i].f28 == 0) {
                                        drop = 1;
                                        message = str_pms_waiting_m_status_attempts_left;
                                    } else {
                                        mp_lobby_slots[i].f20 = 0;
                                        mp_lobby_slots[i].f24 = -1;
                                    }
                                }
                            }
                        }
                        if (drop) {
                            mp_lobby_drop_player(mp_lobby_slots[i].player_id, (u8 *)message);
                        }
                    }
                }
            } else if (!mp_lobby_host_time_is_set()) {
                mp_lobby_host_time_stamp();
            } else if (mp_lobby_host_timed_out()) {
                if (!shown_panel(context)) {
                    if (!~context->pending_state) {
                        const char *title = text_get(0x2ED6);
                        const char *detail = text_get(0x3411);

                        mp_menu_show_message_box(context, title, detail, 4, mp_lobby_must_abort, 0, 0.6f, 0);
                        mp_lobby_leave(1);
                    }
                }
            }
            {
                s32 id = *owner;

                for (n = 0; n < 5; n++) {
                    if (id == mp_lobby_slots[n].player_id) {
                        break;
                    }
                }
            }
            if (n == 5) {
                n = -1;
            }
            if (n != -1) {
                mp_lobby_slots[n].has_headset = voice_headset_is_open() != 0;
                mp_lobby_slots[n].local_players = online_session_state[5];
            }
        }
    } else {
        s32 j;

        for (j = 0; j < 5; j++) {
            mp_lobby_slots[j].f24 = -1;
        }
    }
    if (!shown_panel(context)) {
        s32 k;

        for (k = 0; k < 5; k++) {
            if (mp_lobby_dropped_names[k][0]) {
                libc_sprintf(text, text_get(0x3410), (char *)mp_lobby_dropped_names[k]);
                mp_menu_show_message_box(context, text_get(0x2ED6), text, 4, mp_lobby_must_abort, 0, 0.6f, 0);
                mp_lobby_dropped_names[k][0] = 0;
                break;
            }
        }
    }
    mp_lobby_update_running = 0;
}
