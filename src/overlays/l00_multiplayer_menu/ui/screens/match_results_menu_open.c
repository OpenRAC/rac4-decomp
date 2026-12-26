#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Widget Widget;
typedef struct WidgetVt {
    u8 pad0[0x48];
    void (*setScale)(Widget *, f32, f32);
    u8 pad4C[0xE8 - 0x4C];
    void (*setText)(Widget *, char *);
} WidgetVt;
struct Widget {
    u8 pad0[0x58];
    WidgetVt *vt;
};

typedef struct MatchResultsMenu {
    u8 pad0[0xC8];
    Widget *xC8;
    u8 padCC[0xF4 - 0xCC];
    Widget *xF4[5];
    u8 pad108[0x240 - 0x108];
    s32 gui_id_base;
    u8 pad244[0x350 - 0x244];
    s32 x350;
    u8 pad354[0x370 - 0x354];
    u8 x370[0x50];
    u8 stats_uploaded;
} MatchResultsMenu;

typedef struct Pair {
    s32 a;
    char *b;
} Pair;

typedef struct Pairs {
    Pair p[3];
} Pairs;

typedef struct OnlineSessionState {
    u8 pad0[0x34];
    s32 x34;
    u8 pad38[0xB8 - 0x38];
    u8 xB8;
    u8 padB9[0xFD - 0xB9];
    u8 xFD;
    char xFE[0x258 - 0xFE];
    s32 local_match;
} OnlineSessionState;

typedef struct MatchResults {
    s32 x0;
    u8 pad4[0x7B9 - 0x4];
    u8 x7B9;
} MatchResults;

typedef struct MpSession {
    u8 pad0[0x3C];
    s32 clan;
    s32 x40;
    u8 pad44[0x68 - 0x44];
    s32 x68;
} MpSession;

s32 mp_next_game_channel_id = 0;
s32 mp_next_game_id = 0;
u8 D_00221108 = 0;
u8 D_00221109 = 0;
extern u8 mp_message_deferred_dispatch_enabled;
extern u8 mp_message_prompt_dispatch_enabled;
extern u8 game_settings[];
extern OnlineSessionState online_session_state;
extern MatchResults match_results;
extern MpSession *mp_session;
extern char str_score_post_score[];

extern void mp_screen_setup_frame(MatchResultsMenu *, s32, u32);
extern void mp_screen_start_widgets(MatchResultsMenu *);
extern void *libc_memset(void *, s32, s32);
extern char *text_get(s32);
extern s32 gui_element_set_text_level(s32, char *);
extern void match_results_menu_hide_table(MatchResultsMenu *);
extern void match_results_menu_fill(MatchResultsMenu *);
extern void match_results_menu_show_team_scores(MatchResultsMenu *);
extern void voice_set_team_channel(s32);
extern void mp_clan_request_members(s32);
extern s32 mp_skill_finish_match(void);
extern char *libc_strcpy(void *, void *);
extern s32 net_server_time(s32);
extern s32 libc_snprintf(char *, s32, char *, ...);
extern void net_file_upload(s32, char *, MatchResults *, s32, void *, s32);
extern void match_results_on_score_posted(void);

/* Opens the results screen: titles its three tabs, hides the table, shows the team scores and
   resets the selection state. When the player is in a game it also sends the match record
   through the online connection. */
void match_results_menu_open(MatchResultsMenu *menu) {
    Pairs tabs;
    Pairs t;
    char buf[0x100];
    char name[0x40];
    u32 i;
    s32 j;

    mp_screen_setup_frame(menu, 0x1A, 0xFFFFFFFF);
    mp_screen_start_widgets(menu);
    libc_memset(&t.p[0], 0, 8);
    t.p[0].a = 0x2C;
    t.p[0].b = text_get(0x240D);
    libc_memset(&t.p[1], 0, 8);
    t.p[1].a = 0x2B;
    t.p[1].b = text_get(0x23C6);
    libc_memset(&t.p[2], 0, 8);
    t.p[2].a = 0x2A;
    t.p[2].b = text_get(0x100);
    tabs = t;
    for (i = 0; i < 3; i++) {
        gui_element_set_text_level(menu->gui_id_base | tabs.p[i].a, tabs.p[i].b);
    }
    match_results_menu_hide_table(menu);
    match_results_menu_fill(menu);
    match_results_menu_show_team_scores(menu);
    menu->xC8->vt->setText(menu->xC8, text_get(0x1297));
    if (game_settings[0xBD] == 2) {
        for (j = 0; j < 5; j++) {
            menu->xF4[j]->vt->setScale(menu->xF4[j], 0.9f, 0.9f);
        }
    }
    if (online_session_state.local_match == 0) {
        voice_set_team_channel(1);
    }
    menu->x350 = 0;
    mp_next_game_channel_id = -1;
    mp_message_deferred_dispatch_enabled = 1;
    mp_next_game_id = -1;
    D_00221108 = 0;
    D_00221109 = 0;
    mp_message_prompt_dispatch_enabled = 0;
    if (online_session_state.xB8 != 0 && online_session_state.xFD != 0) {
        mp_clan_request_members(mp_session->clan);
    }
    menu->stats_uploaded = 0;
    if (match_results.x0 > 0) {
        match_results.x7B9 = mp_skill_finish_match() == 2;
        if (mp_session != 0) {
            s32 room = mp_session->x40;
            if (room != 0) {
                s32 who = mp_session->x68;
                libc_strcpy(name, online_session_state.xFE);
                libc_snprintf(buf, 0x100, str_score_post_score, online_session_state.x34, net_server_time(who));
                net_file_upload(room, buf, &match_results, 0x888, (void *)match_results_on_score_posted, 0);
            }
        }
    }
    libc_memset(menu->x370, 0, 0x50);
}
