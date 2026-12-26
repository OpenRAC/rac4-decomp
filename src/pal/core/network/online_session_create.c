#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    char name[10][16];
    char tag[10][8];
    u8 f0F0[10];
    u8 slot_teams[10];
    u8 slot_client_ids[10];
    u8 f10E[10];
    u8 f118[10];
    f32 skill_ratings[10];
    f32 f14C[10];
    s32 account_ids[10];
    s32 f19C;
    s32 f1A0;
    u16 level_id;
    u8 player_count;
    u8 f1A7;
    u8 pad1A8;
    u8 game_mode;
    u8 f1AA;
    u8 pad1AB;
    s16 f1AC;
    u8 f1AE;
    u8 f1AF[10];
    u8 pad1B9[3];
    s32 creation_time;
    s32 object_handle;
} Session;

typedef struct {
    u8 f00;
    char f01[0x14];
    char f15[0x13];
    s32 account_id;
    u8 pad2C[0x1C4 - 0x2C];
} Message;

typedef struct {
    u8 pad00[0x10];
    u8 local_client_id;
    u8 pad11[3];
    s32 local_view_count;
    s32 f18;
    u8 pad1C[4];
    s32 player_count;
    u8 pad24[8];
    s32 f2C;
    u8 f30;
    u8 pad31[3];
    s32 account_id;
    u8 pad38[0xFE - 0x38];
    char player_name[0x144 - 0xFE];
    char clan_tag[0x164 - 0x144];
    s32 skill_ratings[13];
    u16 level_id;
    u8 pad19A[0x258 - 0x19A];
    s32 local_match;
    u8 pad25C[0x63C - 0x25C];
    u8 f63C;
} Game;

typedef struct {
    u8 pad00[0x22];
    s8 team_play;
    u8 pad23;
    s32 f24[13];
} Settings;

typedef struct {
    u8 pad00[0x1C];
    Session *session_data;
} Handle;

typedef struct { u8 b[32]; } Bytes32;
typedef struct { u8 b[24]; } Bytes24;

extern void libc_memset(void *, s32, s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 net_pick_team(s32, s32, s32, s32);
extern void net_on_player_name_reply(void *);
extern s32 random_next_int(void);
extern s32 net_object_create_locked(s32 *, s32, s32, s32, s32, s32, s32, Session *, void *, s32);
extern s32 net_object_get_data(Handle **, s32);
extern s32 net_object_send_state_locked(s32, s32);
extern s32 net_get_session_key(char *);
extern s32 net_send_request_1_31(void *, void (*)(void *), s32);

extern Game online_session_state_pal;
extern Settings net_game_settings_short;
extern u8 str_t_nw_game_settings[];
extern Session local_match_setup;
extern Settings D_00212738;
extern s32 mp_selected_game_mode;
extern s32 mp_selected_level;
extern s32 net_game_settings_class;
extern s32 current_level;
Session *D_0021E070__pal = 0;
Settings *match_rules = 0;
char net_player_name_format[] = "%s";
extern char online_player_name_format[];

/* The CPU's cycle counter. */
static __inline__ s32 cycle_count(void) {
    s32 count;

    __asm__ __volatile__("mfc0 %0, $9\n\tsync.p" : "=r"(count));
    return count;
}

static __inline__ s32 at_most(s32 x) {
    if (x > 0) {
        x = 0;
    }
    return x;
}

/* Copies the settings by hand (`*to = *from` in the original): 64 bytes in blocks of 32, then the last 24.
 * FAKEMATCH, last resort: the four loads of the aligned loop are asm. With `*to = *from` the compiler writes the operands
 * of the alignment test's `or` the other way round: cse keeps the disc's order only when it knows both addresses, and
 * global-alloc then hands their registers out in the wrong order. Written out in C, an aligned 32-byte copy takes its
 * scratch registers from local-alloc instead of reload. Here the second alternative ("m", with "I" for a register) can
 * never hold, so reload has to supply four scratch registers and the stores, as it does in the compiler's own copy loop;
 * that also sets which registers the last 24 bytes get. The do-while (0) keeps the pointer steps behind the stores. */
static __inline__ void copy_settings(u8 *to, const u8 *from) {
    if (((s32)from | (s32)to) & 7) {
        const u8 *end = from + 64;

        do {
            *(Bytes32 *)to = *(const Bytes32 *)from;
            from += 32;
            to += 32;
        } while (from != end);
    } else {
        const u8 *end = from + 64;

        do {
            do {
                __asm__("ld %0, 0(%4)\n\tld %1, 8(%4)\n\tld %2, 16(%4)\n\tld %3, 24(%4)"
                        : "=&r,m"(((s64 *)to)[0]), "=&r,m"(((s64 *)to)[1]), "=&r,m"(((s64 *)to)[2]), "=&r,m"(((s64 *)to)[3])
                        : "r,r"(from), "r,I"(to) : "memory");
            } while (0);
            from += 32;
            to += 32;
        } while (from != end);
    }
    *(Bytes24 *)to = *(const Bytes24 *)from;
}

/* Opens the session a game is played in: fills in its settings and up to ten players, then creates it on the server, or
 * uses the local one when there is no server. Returns 0 on success. */
s32 online_session_create(void) {
    union {
        Session session;
        Message message;
    } u;
    s32 time;
    s32 handle;
    Handle *created;
    s32 mode;
    s32 i, j;
    s32 *level;

    if (D_0021E070__pal) {
        return 1;
    }
    mode = mp_selected_game_mode;
    libc_memset(&u.session, 0, sizeof(u.session));
    u.session.f19C = -1;
    u.session.player_count = online_session_state_pal.local_view_count + online_session_state_pal.f18;
    u.session.f1A0 = -1;
    u.session.level_id = online_session_state_pal.level_id;
    u.session.f1A7 = online_session_state_pal.f63C;
    u.session.game_mode = mp_selected_game_mode;
    u.session.f1AA = mp_selected_level;
    u.session.f1AE = 1;
    u.session.f1AC = 0;
    for (j = 0; j < 10; j++) {
        u.session.f1AF[j] = random_next_int() % 3;
    }
    u.session.creation_time = time = cycle_count();
    copy_settings((u8 *)&D_00212738, (const u8 *)&net_game_settings_short);
    match_rules = &D_00212738;
    for (i = 0; i < 10; i++) {
        s32 players = online_session_state_pal.local_view_count + online_session_state_pal.f18;

        level = online_session_state_pal.skill_ratings;
        if (i < players) {
            if (i == 0) {
                libc_sprintf(u.session.name[i], net_player_name_format, online_session_state_pal.player_name);
                libc_sprintf(u.session.tag[0], net_player_name_format, online_session_state_pal.clan_tag);
                u.session.skill_ratings[0] = level[mode];
                u.session.account_ids[0] = online_session_state_pal.account_id;
            } else {
                libc_sprintf(u.session.name[i], online_player_name_format, online_session_state_pal.player_name, i + 1);
                u.session.skill_ratings[i] = level[mode] > 0 ? 0 : level[mode];
                u.session.account_ids[i] = -1;
            }
            u.session.f10E[i] = 0;
            u.session.slot_client_ids[i] = online_session_state_pal.local_client_id;
            u.session.slot_teams[i] = net_pick_team(u.session.game_mode, net_game_settings_short.team_play != 0, online_session_state_pal.f2C, i);
            u.session.f0F0[i] = online_session_state_pal.f30;
            u.session.f118[i] = 3;
        } else {
            u.session.name[i][0] = 0;
            u.session.tag[i][0] = 0;
            u.session.f10E[i] = 0;
            u.session.slot_client_ids[i] = 0xFF;
            u.session.slot_teams[i] = 0xFF;
            u.session.f0F0[i] = 0xFF;
            u.session.f118[i] = 0;
            u.session.account_ids[i] = -1;
            u.session.skill_ratings[i] = -1.0f;
            u.session.f14C[i] = -1.0f;
        }
    }
    /* FAKEMATCH: no code. Without a reader in memory purge_addressof and flow drop the store to time that the disc has. */
    __asm__("" : : "m"(time));
    if (online_session_state_pal.local_match == 0) {
        if (net_object_create_locked(&handle, 1, 4, 0, 0, 0, 0, &u.session, str_t_nw_game_settings, net_game_settings_class)) {
            return 1;
        }
        if (net_object_get_data(&created, handle)) {
            return 1;
        }
        if (created == 0) {
            return 1;
        }
        D_0021E070__pal = created->session_data;
        D_0021E070__pal->object_handle = handle;
    } else {
        D_0021E070__pal = &local_match_setup;
        *D_0021E070__pal = u.session;
        D_0021E070__pal->object_handle = -1;
    }
    online_session_state_pal.player_count = D_0021E070__pal->player_count;
    if (online_session_state_pal.local_match == 0) {
        if (current_level <= 0 || (current_level >= 0x29 && current_level < 0x51) || current_level == 0x1A0A || current_level == 0x25EC) {
            net_object_send_state_locked(-1, handle);
        }
        level = (s32 *)&online_session_state_pal;
        if (((Game *)level)->local_match == 0) {
            s32 player = ((Game *)level)->account_id;
            u8 kind = ((Game *)level)->local_client_id;

            u.message.account_id = player;
            u.message.f00 = kind;
            u.message.f01[0] = 0;
            net_get_session_key(u.message.f15);
            net_send_request_1_31(&u.message, net_on_player_name_reply, 0);
        }
    }
    return 0;
}
