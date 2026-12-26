#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Widget Widget;
typedef struct WidgetMethods {
    u8 _p0[0x20];
    void (*set_state)(Widget *, s32, s32);
    u8 _p24[4];
    void (*set_name)(Widget *, s32);
    u8 _p2C[0x44 - 0x2C];
    s32 (*get_id_base)(Widget *);
} WidgetMethods;
struct Widget {
    u8 _p0[0x18];
    char name[0x40];
    WidgetMethods *vt;
};

typedef struct MatchResultsMenu {
    u8 _p0[0xB0];
    Widget *items[0x60];
    s32 focused_item;
    u8 _p234[0x240 - 0x234];
    s32 gui_id_base;
    u8 _p244[0x300 - 0x244];
    s32 slot_player_ids[10];
    s32 place_slots[10];
    u8 _p350[0x3C0 - 0x350];
    u8 stats_uploaded;
} MatchResultsMenu;

typedef struct PlayerEntry {
    u8 _p0[0x1C];
    s32 player_id;
} PlayerEntry;

typedef struct PlayerGroup {
    s32 f0;
    s32 count;
    PlayerEntry **list;
} PlayerGroup;

typedef struct FriendList {
    u8 f0;
    s32 front_group;
    u8 _p8[0x28 - 8];
    PlayerGroup groups[1];
} FriendList;

typedef struct IgnoreList {
    u8 f0;
    s32 front_group;
    u8 _p8[0x30 - 8];
    PlayerGroup groups[1];
} IgnoreList;

typedef struct ClanData {
    u8 _p0[0x3D0];
    u8 f3D0;
    s32 front_group;
    u8 f3D8;
    u8 _p3D9[0x3E8 - 0x3D9];
    PlayerGroup groups[1];
} ClanData;

typedef struct LocalPlayer {
    s32 player_id;
} LocalPlayer;

typedef struct Obj60 {
    u8 _p0[0x168];
    u8 f168;
} Obj60;

typedef struct MpSession {
    u8 _p0[0x34];
    LocalPlayer *local_player;
    FriendList *friends;
    ClanData *clan;
    u8 _p40[0x48 - 0x40];
    void *f48;
    IgnoreList *ignores;
    void *ladder;
    u8 _p54[0x60 - 0x54];
    Obj60 *f60;
} MpSession;

typedef struct PopupScreen {
    u8 _p0[0xA8];
    u8 fA8;
} PopupScreen;

typedef struct MpMenuManager {
    u8 _p0[0x94];
    s32 *f94;
    u8 _p98[0x108 - 0x98];
    PopupScreen *popup;
    u8 _p10C[0x118 - 0x10C];
    s32 next_screen;
} MpMenuManager;

typedef struct MatchSetup {
    u8 _p0[0x104];
    u8 slot_client_ids[10];
    u8 _p10E[0x174 - 0x10E];
    s32 account_ids[12];
    s16 level_id;
} MatchSetup;

typedef struct OnlineSessionState {
    u8 _p0[8];
    s32 connection;
    u8 _pC[0xB8 - 0xC];
    u8 fB8;
    u8 _pB9[0xD8 - 0xB9];
    s32 fD8;
    u8 _pDC[0xFD - 0xDC];
    u8 fFD;
    u8 _pFE[0x1DC - 0xFE];
    u8 f1DC[0x250 - 0x1DC];
    u8 is_host;
    u8 report_pending;
    u8 _p252[0x258 - 0x252];
    s32 local_match;
    s32 f25C;
    u8 _p260[0x2E0 - 0x260];
    char game_info[0x490 - 0x2E0];
    u8 f490[8];
} OnlineSessionState;

typedef struct Request {
    s32 f0;
    s32 f4;
    s32 f8;
    char pad[0xF];
    char name[0x1A0 - 0x1B];
} Request;

typedef struct Str33 {
    char s[0x21];
} Str33;

typedef struct Ids {
    s32 s[4];
} Ids;

typedef struct Blk {
    s32 w[100];
} Blk;

s32 match_results_menu_exit_countdown = 0;
s32 mp_next_game_channel_id = -1;
s32 mp_next_game_id = -1;
u8 D_00221108 = 0;
u8 D_00221109 = 0;

extern MpMenuManager *mp_menu_manager;
extern MpSession *mp_session;
extern MatchSetup *match_setup;
extern OnlineSessionState online_session_state;
extern s32 D_00223400;
extern s32 mp_lobby_slots[];
extern char match_results_empty_label[];
extern Ids match_results_choice_actions_initial;
extern char match_results_name_format[];
extern Str33 str_i_ll_get_another_game_started;

extern void *libc_memset(void *, s32, s32);
extern char *libc_strncpy(char *, char *, s32);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void net_game_report_set_from_info(char *arg0);
extern void net_reset_game_data(void);
extern void gui_element_set_text_level(void *, void *);
extern s32 mp_game_setting_index(s32);
extern void mp_game_settings_load_from_record(void *, void *);
extern s32 mp_ignore_add(IgnoreList *, s32);
extern void mp_ignore_remove(IgnoreList *, s32);
extern s32 net_get_host_index_locked(s32 arg0, s32 arg1);
extern void level_change_request(s32, s32, s32);
extern s32 text_get(s32 arg0);
extern void mp_lobby_log_out(void);
extern s32 mp_message_send(Request *request);
extern void mp_game_join_with_dialogs(s32, s32, s32, s32);
extern s32 mp_lobby_slot_find(s32 arg0);
extern int *mp_game_settings_construct(int *arg0);
extern void mp_game_settings_destructor(int *arg0, int arg1);
extern s32 mp_game_setting_value_get(s32 *a0, s32 a1);
extern void mp_game_settings_load_from_game_info(s32 object, s32 source);
extern void mp_lobby_disband(void);
extern s32 mp_lobby_move_to_new_channel(void);
extern s32 mp_lobby_channel_create(void);
extern s32 mp_lobby_leave(s32 send_request);
extern s32 mp_menu_show_message_box(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 (*arg4)(void), s32 arg5, f32 arg6, s32 arg7);
extern s32 mp_menu_show_choice_box(void *arg0, s32 arg1, const u32 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern s32 mp_lobby_must_abort(void);
extern s32 mp_screen_input_selected_widget(MatchResultsMenu *arg0, s32 arg1);
extern void mp_screen_set_hint(MatchResultsMenu *arg0, u32 arg1);
extern void create_game_menu_remember_game(s32 *arg0);
extern void keep_four_largest_values(s32 value, s32 *items);
extern s32 sum_four_ints(s32 *arg0);
extern s32 mp_menu_play_sound(s32);
extern s32 mp_buddies_add(FriendList *, s32);
extern s32 mp_buddies_remove(u8 *arg0, s32 arg1);
extern void mp_game_leave(void *);
extern void mp_ladder_write_stats(s32 arg0, s32 arg1, Blk *arg2);
extern s32 mp_ladder_read_stats(s32 arg0, s32 id, s32 which, Blk *buf);
extern s32 mp_channel_join_game_chat(u8 *arg0, s32 *arg1);

/* Returns the current buddy list, or 0 when there is none. */
static inline PlayerGroup *Cur38(FriendList *p) {
    PlayerGroup *g = 0;
    if (p->f0 != 0 && p->front_group >= 0) {
        g = &p->groups[p->front_group];
    }
    return g;
}

/* Returns the current ignore list, or 0 when there is none. */
static inline PlayerGroup *Cur4C(IgnoreList *p) {
    PlayerGroup *g = 0;
    if (p->f0 != 0 && p->front_group >= 0) {
        g = &p->groups[p->front_group];
    }
    return g;
}

/* Returns the current member list of the object at +0x3C of the session, or 0 when there is
   none. */
static inline PlayerGroup *Cur3C(ClanData *p) {
    PlayerGroup *g = 0;
    if (p->f3D0 != 0 && p->front_group >= 0) {
        g = &p->groups[p->front_group];
    }
    return g;
}

/* Returns 1 when there is a current member list and the flag at +0x3D8 is still clear. */
static inline s32 NeedsStats(ClanData *p) {
    u8 r = 0;
    PlayerGroup *g = Cur3C(p);
    if (g != 0 && p->f3D8 == 0) {
        r++;
    }
    return r;
}

/* Returns 1 when the player id is in the current buddy list. */
static inline u8 Has38(FriendList *p, s32 id) {
    s32 found = 0;
    s32 i;
    PlayerGroup *g = Cur38(p);
    if (g != 0) {
        for (i = 0; i < g->count; i++) {
            if (g->list[i]->player_id == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Returns 1 when the player id is in the current ignore list. */
static inline u8 Has4C(IgnoreList *p, s32 id) {
    s32 found = 0;
    s32 i;
    PlayerGroup *g = Cur4C(p);
    if (g != 0) {
        for (i = 0; i < g->count; i++) {
            if (g->list[i]->player_id == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

typedef struct Flag {
    u8 v;
} Flag;

/* Returns 1 when the host id differs from the given none value and equals the local player's id. */
static inline u8 IsHost(s32 none) {
    Flag r;
    s32 v = mp_session->local_player->player_id;
    r.v = 0;
    if (v != none) {
        r.v = v == mp_lobby_slots[0];
    }
    return r.v;
}

/* Stores the flag that D_00221109 holds. */
static inline void Set(u8 v) { D_00221109 = v; }
/* Returns 1 when the id is not -1. */
static inline u8 Valid(s32 id) {
    return ~id != 0;
}

/* Handles a message for the results screen: updates the continue button, leaves or returns to
   the lobby, and on a player row offers to add or remove a buddy or ignore entry. It also
   averages member statistics and uploads them once. Returns nonzero when the message is
   consumed. */
s32 match_results_menu_handle_message(MatchResultsMenu *menu, s32 msg) {
    s32 buf[0x470 / 4];
    MpMenuManager *manager;
    LocalPlayer *local_player;
    FriendList *buddies;
    void *g48;
    IgnoreList *ignored;
    Obj60 *g60;
    s32 handled;
    s32 flag;
    s32 f688;
    s32 f68C;
    Flag okf;
    s32 state;
    s32 called;
    OnlineSessionState *prof;
    MpSession *g;

    manager = mp_menu_manager;
    g = mp_session;
    local_player = g->local_player;
    handled = 0;
    buddies = g->friends;
    g48 = g->f48;
    ignored = g->ignores;
    g60 = g->f60;
    mp_game_settings_construct(buf);
    prof = &online_session_state;
    if (prof->report_pending != 0) {
        net_game_report_set_from_info(prof->game_info);
        prof->report_pending = 0;
        mp_game_settings_load_from_game_info((s32)buf, (s32)prof->game_info);
    } else {
        mp_game_settings_load_from_record(buf, prof->f490);
    }
    f688 = 0;
    f68C = 0;
    flag = mp_game_setting_value_get(buf, mp_game_setting_index(0x3A)) != 0;

    if (online_session_state.fB8 != 0 && online_session_state.fFD != 0 && menu->stats_uploaded == 0) {
        s32 net;
        ClanData *room;

        room = mp_session->clan;
        net = (s32)mp_session->ladder;
        if ((u8)NeedsStats(room)) {
            PlayerGroup *ent = 0;

            menu->stats_uploaded = 1;
            ent = Cur3C(room);
            if (ent != 0) {
                s32 top0[4];
                s32 top1[4];
                s32 top2[4];
                s32 top3[4];
                s32 top4[4];
                s32 top5[4];
                s32 sum0;
                s32 sum1;
                s32 sum2;
                s32 sum3;
                s32 sum4;
                s32 sum5;
                s32 count;
                Blk blk;
                s32 i;

                libc_memset(top0, 0, 0x10);
                libc_memset(top1, 0, 0x10);
                libc_memset(top2, 0, 0x10);
                libc_memset(top3, 0, 0x10);
                libc_memset(top4, 0, 0x10);
                libc_memset(top5, 0, 0x10);
                sum0 = 0;
                sum1 = 0;
                sum2 = 0;
                sum3 = 0;
                sum4 = 0;
                sum5 = 0;
                {
                    s32 n = ent->count;

                    if (n > 0x40) {
                        count = 0x40;
                    } else {
                        count = n;
                    }
                }
                if (count > 0) {
                    s32 num;
                    s32 q0;
                    s32 q1;
                    s32 q2;
                    s32 q3;
                    s32 q4;
                    s32 q5;
                    s32 a0;
                    s32 a1;
                    s32 a2;
                    s32 a3;
                    s32 a4;
                    s32 a5;

                    for (i = 0; i < count; i++) {
                        if (mp_ladder_read_stats(net, ent->list[i]->player_id, 0, &blk)) {
                            s32 v0 = blk.w[2];
                            s32 v1 = blk.w[17];
                            s32 v2 = blk.w[11];
                            s32 v3 = blk.w[24];
                            s32 v4 = blk.w[31];
                            s32 v5 = blk.w[38];

                            sum0 += v0;
                            sum1 += v1;
                            sum2 += v2;
                            keep_four_largest_values(v0, top0);
                            sum3 += v3;
                            keep_four_largest_values(v1, top1);
                            sum4 += v4;
                            keep_four_largest_values(v2, top2);
                            sum5 += v5;
                            keep_four_largest_values(v3, top3);
                            keep_four_largest_values(v4, top4);
                            keep_four_largest_values(v5, top5);
                        }
                    }
                    num = count < 5 ? count : 4;
                    q0 = sum_four_ints(top0) / num;
                    q1 = sum_four_ints(top1) / num;
                    q2 = sum_four_ints(top2) / num;
                    q3 = sum_four_ints(top3) / num;
                    q4 = sum_four_ints(top4) / num;
                    q5 = sum_four_ints(top5) / num;
                    a0 = sum0 / count;
                    a1 = sum1 / count;
                    a2 = sum2 / count;
                    a3 = sum3 / count;
                    a4 = sum4 / count;
                    a5 = sum5 / count;
                    if (mp_ladder_read_stats(net, online_session_state.fD8, 1, &blk)) {
                        blk.w[4] = a0;
                        blk.w[5] = a1;
                        blk.w[6] = a2;
                        blk.w[7] = a3;
                        blk.w[8] = a4;
                        blk.w[9] = a5;
                        blk.w[10] = q0;
                        blk.w[11] = q1;
                        blk.w[12] = q2;
                        blk.w[13] = q3;
                        blk.w[14] = q4;
                        blk.w[15] = q5;
                        mp_ladder_write_stats(net, 1, &blk);
                    }
                }
            }
        }
    }

    okf.v = 0;
    {
    s32 none = -1;

    if (Valid(mp_lobby_slots[0])) {
        if (IsHost(none) && match_setup != 0) {
            s32 pid;
            s32 idx;
            s32 i;

            net_get_host_index_locked((s32)&pid, online_session_state.connection);
            idx = -1;
            for (i = 0; i < 10; i++) {
                if (pid == match_setup->slot_client_ids[i]) {
                    idx = i;
                    break;
                }
            }
            if (idx != -1) {
                s32 who = match_setup->account_ids[idx];
                s32 id;

                if (who == -1) {
                    id = mp_lobby_slots[0];
                } else {
                    id = mp_lobby_slot_find(who);
                }
                okf.v = Valid(id);
            }
        }
    } else {
        okf.v = online_session_state.is_host;
    }
    }

    if (flag) {
        if (okf.v == 0) {
            menu->items[6]->vt->set_name(menu->items[6], text_get(0xF8C));
        } else {
            menu->items[6]->vt->set_name(menu->items[6], text_get(0x1297));
        }
        menu->items[6]->vt->set_state(menu->items[6], 3, 0);
    } else if (mp_next_game_channel_id >= 0 && mp_next_game_id >= 0) {
        f688 = 1;
        menu->items[6]->vt->set_name(menu->items[6], text_get(0xF8C));
        menu->items[6]->vt->set_state(menu->items[6], 4, 0);
    } else if (okf.v == 0) {
        menu->items[6]->vt->set_name(menu->items[6], text_get(0xF8C));
        menu->items[6]->vt->set_state(menu->items[6], 3, 0);
    } else if (D_00221109 == 0) {
        f68C = 1;
        menu->items[6]->vt->set_name(menu->items[6], text_get(0x1297));
        menu->items[6]->vt->set_state(menu->items[6], 4, 0);
    } else {
        menu->items[6]->vt->set_name(menu->items[6], text_get(0xF8C));
        menu->items[6]->vt->set_state(menu->items[6], 3, 0);
    }

    if ((u32)(menu->focused_item - 7) < 10) {
        s32 id = menu->slot_player_ids[menu->place_slots[menu->focused_item - 7]];

        if (id != -1 && id != local_player->player_id && (Cur38(buddies) != 0 || Cur4C(ignored) != 0)) {
            gui_element_set_text_level((void *)(menu->gui_id_base | 0x2B), (void *)text_get(0x23C6));
        } else {
            gui_element_set_text_level((void *)(menu->gui_id_base | 0x2B), match_results_empty_label);
        }
    } else {
        gui_element_set_text_level((void *)(menu->gui_id_base | 0x2B), (void *)text_get(0x23C6));
    }

    if (menu->focused_item != -1) {
        mp_screen_set_hint(menu, menu->items[menu->focused_item]->vt->get_id_base(menu->items[menu->focused_item]));
    } else {
        mp_screen_set_hint(menu, -1);
    }

    called = 0;
    state = 0x12;
    if (match_results_menu_exit_countdown != 0) {
        match_results_menu_exit_countdown--;
        if (match_results_menu_exit_countdown == 0) {
            state = 0xC;
        }
    } else if (msg == 5) {
        s32 none = -1;

        if (Valid(mp_lobby_slots[0])) {
            net_reset_game_data();
            called = 1;
            mp_game_leave(g48);
            if (IsHost(none)) {
                if (mp_lobby_move_to_new_channel() == 0) {
                    mp_menu_show_message_box(manager, text_get(0x3105), text_get(0x3639), 4, mp_lobby_must_abort, 0, 0.6f, 0);
                    mp_lobby_disband();
                    state = 0x1B;
                } else {
                    state = 0x1C;
                }
            } else if (mp_lobby_channel_create() != 0) {
                state = 0x1C;
            } else {
                if (mp_menu_show_message_box(manager, text_get(0x30FD), text_get(0x30FE), 3, 0, 0, 0.6f, 0) == 1) {
                    mp_lobby_leave(1);
                    state = 0x1B;
                }
            }
        } else {
            state = 0x1B;
        }
        handled = 1;
    } else if (msg == 7 && online_session_state.local_match == 0) {
        if (menu->focused_item == 6) {
            if (online_session_state.f25C != 0) {
                level_change_request(match_setup->level_id, 0, -1);
            } else if (f688) {
                net_reset_game_data();
                mp_game_leave(g48);
                mp_game_join_with_dialogs(mp_next_game_channel_id, mp_next_game_id, (s32)online_session_state.f1DC, 0);
            } else if (f68C) {
                Request req;
                s32 r;

                create_game_menu_remember_game(manager->f94);
                req.f0 = D_00223400;
                req.f4 = 0;
                {
                    *(Str33 *)req.name = str_i_ll_get_another_game_started;
                }
                {
                    s32 yes = 1;

                    do {
                        r = mp_message_send(&req);
                        if (r == 0) {
                            MpMenuManager *c = mp_menu_manager;
                            s32 x = mp_menu_show_message_box(c, text_get(0x2ED6), text_get(0x3426), 0x18, 0, 0, 0.6f, 0);

                            if (x == 0x10) {
                                r = 1;
                            } else {
                                r = 0;
                            }
                        } else {
                            Set(yes);
                            match_results_menu_exit_countdown = 0x1E;
                        }
                    } while (r == 0);
                }
            }
            handled = 1;
        } else if ((u32)(menu->focused_item - 7) < 10) {
            s32 n = 0;
            Ids labels;
            s32 id;

            {
                Ids tmp;

                tmp.s[0] = text_get(0x3427);
                tmp.s[1] = text_get(0x3428);
                tmp.s[2] = text_get(0x3429);
                tmp.s[3] = text_get(0x342A);
                labels = tmp;
            }
            {
            s32 list[4];
            Ids types;
            char name[0x10];
            char text[0x40];

            libc_memset(list, 0, 0x10);
            types = match_results_choice_actions_initial;
            id = menu->slot_player_ids[menu->place_slots[menu->focused_item - 7]];
            if (id != -1 && id != local_player->player_id) {
                s32 has38 = 0;
                s32 has4C = 0;

                if (Cur38(buddies) != 0) {
                    if (Has38(buddies, id)) {
                        list[n] = labels.s[2];
                        types.s[n] = 2;
                        has38 = 1;
                        n++;
                    } else {
                        list[n] = labels.s[0];
                        types.s[n] = 0;
                        n++;
                    }
                }
                if (Cur4C(ignored) != 0) {
                    if (Has4C(ignored, id)) {
                        list[n] = labels.s[3];
                        types.s[n] = 3;
                        n++;
                        has4C = 1;
                    } else {
                        list[n] = labels.s[1];
                        types.s[n] = 1;
                        n++;
                    }
                }
                if (n > 0) {
                    MpMenuManager *c = mp_menu_manager;
                    s32 r = mp_menu_show_choice_box(c, text_get(0x342B), (u32 *)list, n, 0, 0, 1);

                    if (r != -1) {
                        switch (types.s[r]) {
                        case 0: {
                            IgnoreList *r4C = mp_session->ignores;

                            if (has4C) {
                                mp_ignore_remove(r4C, id);
                            }
                            if (mp_buddies_add(buddies, id)) {
                                libc_sprintf((s8 *)name, (s8 *)match_results_name_format, text_get(0xF98));
                            } else {
                                libc_sprintf((s8 *)name, (s8 *)match_results_name_format, text_get(0xF99));
                            }
                            mp_menu_show_message_box(mp_menu_manager, (s32)name, (s32)match_results_empty_label, 4, 0, 0, 0.6f, 0);
                            break;
                        }
                        case 2: {
                            MpMenuManager *c;

                            libc_strncpy(name, menu->items[menu->focused_item]->name, 0xE);
                            name[0xE] = 0;
                            libc_sprintf((s8 *)text, (s8 *)text_get(0x1034), name);
                            c = mp_menu_manager;
                            if (mp_menu_show_message_box(c, (s32)text, text_get(0x1031), 3, 0, 0, 0.6f, 0) == 1) {
                                mp_buddies_remove((u8 *)mp_session->friends, id);
                            }
                            break;
                        }
                        case 1: {
                            if (has38) {
                                mp_buddies_remove((u8 *)buddies, id);
                            }
                            if (mp_ignore_add(ignored, id)) {
                                libc_sprintf((s8 *)name, (s8 *)match_results_name_format, text_get(0xF9E));
                            } else {
                                libc_sprintf((s8 *)name, (s8 *)match_results_name_format, text_get(0xF9F));
                            }
                            mp_menu_show_message_box(mp_menu_manager, (s32)name, (s32)match_results_empty_label, 4, 0, 0, 0.6f, 0);
                            break;
                        }
                        case 3: {
                            MpMenuManager *c;

                            libc_strncpy(name, menu->items[menu->focused_item]->name, 0xE);
                            name[0xE] = 0;
                            libc_sprintf((s8 *)text, (s8 *)text_get(0x1034), name);
                            c = mp_menu_manager;
                            if (mp_menu_show_message_box(c, (s32)text, text_get(0x1031), 3, 0, 0, 0.6f, 0) == 1) {
                                mp_ignore_remove(mp_session->ignores, id);
                            }
                            break;
                        }
                        }
                    }
                }
            }
            }
            handled = 1;
        }
    }

    if (D_00221108 != 0) {
        PopupScreen *pop = manager->popup;
        PopupScreen *act = 0;

        if (pop != 0 && pop->fA8 == 1) {
            act = pop;
        }
        if (act == 0) {
            D_00221108 = 0;
            handled = 1;
            mp_menu_show_message_box(manager, (s32)match_results_empty_label, text_get(0x173A), 4, 0, 0, 0.6f, 0);
        }
    }

    if (state != 0x12) {
        s32 done;

        if (called == 0) {
            net_reset_game_data();
            mp_game_leave(g48);
        }
        g60->f168 = 0;
        if (state != 0x1C) {
            done = 0;
            do {
                if (mp_channel_join_game_chat((u8 *)g60, 0) == 0) {
                    if (mp_menu_show_message_box(manager, text_get(0x2ED6), text_get(0x3633), 0x28, 0, 0, 0.6f, 0) == 0x20) {
                        mp_lobby_log_out();
                        state = 0xE;
                        done = 1;
                    }
                } else {
                    done = 1;
                }
            } while (done == 0);
        }
        handled = 1;
        mp_menu_play_sound(0x2C);
        manager->next_screen = state;
    }

    if (handled == 0) {
        handled = mp_screen_input_selected_widget(menu, msg);
    }
    if ((u32)(menu->focused_item - 6) < 0xB) {
        menu->items[menu->focused_item]->vt->set_state(menu->items[menu->focused_item], 5, 0);
    }
    mp_game_settings_destructor(buf, 2);
    return handled;
}
