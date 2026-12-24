#include "common.h"

typedef struct {
    u8 pad00[0x10E];
    u8 state;
} Match;

typedef struct {
    u8 pad00[0x30];
    u8 flag;
} Session;

typedef struct {
    u8 pad00[0x34];
    s32 *owner;
    u8 pad38[4];
    Session *session;
} Network;

typedef struct {
    u8 pad00[0x298];
    u8 leader;
} Lobby;

extern Match *D_0021DFE8;
extern void *D_00220D14;
extern s32 D_003B1738[];
extern Network *D_002233A4;
extern s32 func_0045E038(s32);
extern s32 func_L00_00719A28(void *, s32, s32, s32, void *, s32, f32, s32);
extern void func_L00_00719EE8(void);
extern void func_L00_0075BA00(Lobby *, s32);

typedef struct {
    u8 on;
} Flag;

/* Whether the player leads the party. */
static inline u8 is_leader(void) {
    Flag same;
    s32 leader = *D_002233A4->owner;

    same.on = 0;
    if (leader != -1) {
        same.on = leader == D_003B1738[0];
    }
    return same.on;
}

/* 1 for a real player id. */
static inline s32 is_valid(s32 id) {
    s32 valid = 0;

    if (id != -1) {
        valid = 1;
    }
    return valid;
}

/* Ask the player to confirm the lobby action, with a prompt that depends on who owns the session, and do it when accepted. */
void func_L00_0075A6D0(Lobby *lobby) {
    void *window = D_00220D14;
    s32 answer;

    if (D_0021DFE8 != 0 && D_0021DFE8->state >= 7) {
        return;
    }
    if (is_valid(D_003B1738[0]) && !is_leader()) {
        answer = func_L00_00719A28(window, func_0045E038(0x30FD), func_0045E038(0x30FE), 3, func_L00_00719EE8, 0, 0.6f, 0);
    } else if (lobby->leader != 0 && D_002233A4->session->flag != 0) {
        answer = func_L00_00719A28(window, func_0045E038(0x30FF), func_0045E038(0x3638), 3, func_L00_00719EE8, 0, 0.6f, 0);
    } else {
        answer = func_L00_00719A28(window, func_0045E038(0x30FF), func_0045E038(0x1643), 3, func_L00_00719EE8, 0, 0.6f, 0);
    }
    if (answer == 1) {
        func_L00_0075BA00(lobby, 0);
    }
}
