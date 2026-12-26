#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern char *libc_strncpy(char *, char *, s32);
extern s32 net_pick_team(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern u8 online_session_state[];

typedef struct {
    char name[16];
} PlayerNameEntry;

typedef struct {
    char name[4];
    u8 term;
    u8 pad[3];
} ClanTagEntry;

typedef struct {
    PlayerNameEntry ent[10];
    ClanTagEntry sub[10];
    u8 fF0[10];
    u8 slot_teams[10];
    u8 tbl[10];
    u8 cur[10];
    u8 pad[0x91];
    u8 game_mode;
} Rec;

Rec *match_setup = 0;
s8 *match_rules = 0;

/* Receive handler for a player's slot update (team, state, name and tag). A host applies it when
   the sender owns that slot, or records it as a join request; otherwise the slot number and
   state are stored as pending. Returns 0x20, the message size. */
s32 net_on_player_update(s32 a0, s32 a1, s32 sender, u8 *message) {
    Rec *session;
    u32 state_byte;
    u8 state;

    if (online_session_state[0x250] != 0) {
        session = match_setup;
        if (session != 0) {
            state_byte = message[6];
            state = state_byte;
            if (state == 1) {
                if (session->tbl[*(s32 *)message] != 0xFF && session->tbl[*(s32 *)message] == sender) {
                    if (session->cur[0] >= 7) {
                        *(s32 *)(online_session_state + 0x66C + *(s32 *)message * 4) = 3;
                        *(s32 *)(online_session_state + 0x644 + *(s32 *)message * 4) = sender;
                    } else {
                        *(s32 *)(online_session_state + 0x644 + *(s32 *)message * 4) = sender;
                        *(s32 *)(online_session_state + 0x66C + *(s32 *)message * 4) = 2;
                        session->cur[*(s32 *)message] = 0;
                    }
                }
            } else {
                if (session->tbl[*(s32 *)message] != 0xFF && session->tbl[*(s32 *)message] == sender) {
                    if (session->cur[0] >= 7) {
                        if (state >= 7) {
                            session->cur[*(s32 *)message] = state_byte;
                        }
                    } else {
                        if (state != 6) {
                            libc_strncpy(session->ent[*(s32 *)message].name, (char *)(message + 7), 0x10);
                            match_setup->ent[*(s32 *)message].name[15] = 0;
                            libc_strncpy(match_setup->sub[*(s32 *)message].name, (char *)(message + 0x17), 4);
                            match_setup->sub[*(s32 *)message].term = 0;
                            match_setup->slot_teams[*(s32 *)message] = net_pick_team(match_setup->game_mode, match_rules[0x22] != 0, message[4], *(s32 *)message);
                            match_setup->fF0[*(s32 *)message] = message[5];
                        }
                        match_setup->cur[*(s32 *)message] = message[6];
                    }
                }
            }
        }
    } else {
        *(s32 *)(online_session_state + 0x694) = 1;
        *(s32 *)(online_session_state + 0x698) = message[6];
        *(s32 *)(online_session_state + 0x69C) = *(s32 *)message;
    }
    return 0x20;
}
