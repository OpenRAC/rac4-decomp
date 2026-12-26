#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

/* A place kept for a player until a time. */
typedef struct {
    s32 id;
    s32 time;
} Slot;

typedef struct {
    u8 pad0[8];
    s32 connection;
    u8 padC[0x10];
    s32 client_count;
    s32 player_count;
    s32 max_players;
    u8 pad28[0x14];
    s32 reservation_count;
    Slot reservations[10];
    s32 f90[10];
    u8 padB8[0x170];
    s32 client_ids[10];
    u8 is_host;
    u8 pad251[7];
    s32 local_match;
    u8 pad25C[0x59C];
    u8 f7F8;
} OnlineSessionState;

typedef struct {
    char player_names[10][16];
    char clan_tags[10][8];
    u8 fF0[10];
    u8 slot_teams[10];
    u8 slot_client_ids[10];
    u8 f10E[10];
    u8 pad118[0xC];
    f32 skill_ratings[10];
    u8 pad14C[0x28];
    s32 account_ids[10];
    u8 pad19C[0xA];
    u8 player_count;
    u8 pad1A7[2];
    u8 game_mode;
    u8 pad1AA[0x16];
    s32 object_handle;
} MatchSetup;

typedef struct {
    s32 player_count;
    s32 account_id;
    s32 reservation_id;
    s32 fC;
    s32 skill_ratings[6];
    s16 team_choices[2];
    u8 f2C[2][2];
    char player_names[2][16];
    char clan_tag[8];
} JoinRequest;

typedef struct {
    s32 result;
    u8 client_id;
    char player_names[10][16];
    char clan_tags[10][8];
} JoinReply;

extern OnlineSessionState online_session_state;
extern s32 mp_selected_game_mode;
extern s32 net_player_names_message_type;
extern char net_player_name_format[];
extern s32 current_level;
MatchSetup *match_setup[1] = {0};
s8 *match_rules = 0;
extern void *libc_memset(void *, s32, u32);
extern s32 libc_sprintf(char *, const char *, ...);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_request_game_report(void);
extern s32 net_pick_team(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 net_is_player_barred(s32 arg0);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern s32 net_object_send_state_locked(s32, s32);

#define IS_OPEN() (D_0021DE10 <= 0 || (D_0021DE10 >= 41 && D_0021DE10 <= 80) || D_0021DE10 == 6666 || D_0021DE10 == 9708)

/* Fills a kept place with the last one. */
static __inline__ void drop(Slot *slots, s32 k) {
    online_session_state.reservation_count--;
    slots[k] = slots[online_session_state.reservation_count];
}

/* Copies a kept place. */
static __inline__ void copy_slot(Slot *to, const Slot *from) {
    *to = *from;
}

/* Answers a player who asks to join: refuses when the game has started, is full or does not know the player, else gives the player and the guests places, and sends the list of names back. */
s32 net_on_join_request(s32 a0, s32 a1, s32 id, JoinRequest *request) {
    JoinReply reply;
    Slot kept[10];

    if (online_session_state.is_host != 0 && match_setup[0] != 0) {
        libc_memset(&reply, 0, sizeof(reply));
        reply.result = 1;
        reply.client_id = id;
        if (match_setup[0]->f10E[0] >= 7) {
            reply.result = 5;
        }
        if (net_is_player_barred(request->account_id) != 0) {
            reply.result = 7;
        }
        if (reply.result == 1) {
            s32 i;

            for (i = 0; i < online_session_state.max_players; i++) {
                if (match_setup[0]->slot_client_ids[i] == id) {
                    reply.result = 3;
                }
            }
        }
        if (reply.result == 1) {
            s32 wanted = request->player_count + request->fC;
            s32 free = 0;
            s32 open;
            s32 now;
            s32 i, k, n;

            for (i = 0; i < online_session_state.max_players; i++) {
                if (match_setup[0]->slot_client_ids[i] == 0xFF) {
                    free++;
                }
            }
            now = func_0012FEB0(timer_get_ticks(), 0x24000);
            for (k = 0; k < online_session_state.reservation_count; k++) {
                if (online_session_state.reservations[k].time < now) {
                    drop(online_session_state.reservations, k);
                }
            }
            open = free;
            for (n = 0; n < online_session_state.reservation_count; n++) {
                if (online_session_state.reservations[n].id != request->reservation_id) {
                    open--;
                }
            }
            if (open < wanted) {
                reply.result = 2;
            }
        }
        if (reply.result == 1) {
            s32 found = 0;
            s32 i;

            for (i = 0; i < online_session_state.client_count; i++) {
                if (online_session_state.client_ids[i] == id) {
                    found = 1;
                }
            }
            if (!found) {
                reply.result = 3;
            }
        }
        if (reply.result == 1) {
            s32 mode = mp_selected_game_mode;
            s32 first = -1;
            s32 count = 0;
            s32 i;

            match_setup[0]->player_count += request->player_count;
            online_session_state.player_count = match_setup[0]->player_count;
            for (i = 0; i < online_session_state.max_players; i++) {
                if (match_setup[0]->slot_client_ids[i] == 0xFF) {
                    if (count < request->player_count) {
                        match_setup[0]->slot_client_ids[i] = id;
                        if (first == -1) {
                            first = i;
                        }
                        libc_sprintf(match_setup[0]->player_names[i], net_player_name_format, request->player_names[count]);
                        libc_sprintf(match_setup[0]->clan_tags[i], net_player_name_format, request->clan_tag);
                        libc_sprintf(reply.player_names[i], net_player_name_format, request->player_names[count]);
                        libc_sprintf(reply.clan_tags[i], net_player_name_format, request->clan_tag);
                        match_setup[0]->f10E[i] = 0;
                        match_setup[0]->slot_teams[i] = net_pick_team(match_setup[0]->game_mode, match_rules[0x22] != 0, request->team_choices[count], i);
                        match_setup[0]->fF0[i] = request->f2C[count][0];
                        match_setup[0]->account_ids[i] = request->account_id;
                        if (count == 0) {
                            match_setup[0]->skill_ratings[i] = request->skill_ratings[mode];
                        } else {
                            match_setup[0]->skill_ratings[i] = request->skill_ratings[mode] > 0 ? 0 : request->skill_ratings[mode];
                        }
                        count++;
                    }
                } else {
                    libc_sprintf(reply.player_names[i], net_player_name_format, match_setup[0]->player_names[i]);
                    libc_sprintf(reply.clan_tags[i], net_player_name_format, match_setup[0]->clan_tags[i]);
                }
            }
            if (request->reservation_id != -1) {
                s32 total = 0;
                s32 left = request->player_count;
                s32 i, k, n;

                for (i = 0; i < online_session_state.reservation_count; i++) {
                    if (left == 0 || online_session_state.reservations[i].id != request->reservation_id) {
                        kept[total] = online_session_state.reservations[i];
                        total++;
                    } else {
                        left--;
                    }
                }
                for (k = 0; k < total; k++) {
                    copy_slot(&online_session_state.reservations[k], &kept[k]);
                }
                online_session_state.reservation_count = total;
                if (request->fC > 0) {
                    for (n = 0; n < request->fC; n++) {
                        u64 cycles = timer_get_ticks();

                        s32 *time = &online_session_state.reservations[online_session_state.reservation_count].time;

                        *time = (s32)func_0012FEB0(cycles, 0x24000) + 10000;
                        online_session_state.reservations[online_session_state.reservation_count].id = request->reservation_id;
                        online_session_state.reservation_count++;
                    }
                    if (first != -1) {
                        online_session_state.f90[first] = request->reservation_id;
                    }
                }
            }
            if (IS_OPEN()) {
                net_object_send_state_locked(-1, match_setup[0]->object_handle);
            }
            net_request_game_report();
        }
        if (IS_OPEN()) {
            if (online_session_state.local_match == 0) {
                dme_send_app(online_session_state.f7F8 | 0x50, online_session_state.connection, -1, net_player_names_message_type, sizeof(reply), &reply);
            }
        }
    }
    return 88;
}
