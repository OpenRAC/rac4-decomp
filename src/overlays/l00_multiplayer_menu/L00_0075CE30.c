#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0xF];
    char f1B[0x1A];
    u8 f35;
    char f36[0x20];
} Message;

typedef struct Peer Peer;
struct Peer {
    s32 f0;
    s32 f4;
    s32 f8;
    char _pC[0x190];
    Peer *f19C;
};

typedef struct {
    char _p0[0x34];
    s32 *f34;
} Session;

typedef s32 (*Predicate)(void *);

extern void *D_00220D14;
extern Peer *D_00220A10;
extern s32 D_003B1738[];
extern Session *D_002233A4;
extern char D_00221660[];
extern s32 func_0045E038(s32);
extern s32 func_0011D9A8(const char *, const char *, ...);
extern s32 func_0011D920(char *, const char *, ...);
extern char *func_0011A9EC(char *, const char *);
extern char *func_0011AFC8(char *, const char *, s32);
extern s32 func_L00_00719A28(void *, s32, s32, s32, Predicate, s32, f32, s32);
extern s32 func_L00_00719EE8(void *);
extern void func_L00_0070E588(void);
extern s32 func_L00_0070F878(s32);
extern s32 func_L00_0070BBE0(s32, s32, s32, s32);

typedef struct {
    u8 value;
} Flag;

/* Whether the player is in a party. */
static inline u8 in_party(void) {
    s32 joined = 0;

    if (D_003B1738[0] != -1) {
        joined = 1;
    }
    return joined;
}

/* Whether the player leads the party. */
static inline u8 is_leader(void) {
    Flag same;
    s32 leader = *D_002233A4->f34;

    same.value = 0;
    if (leader != -1) {
        same.value = leader == D_003B1738[0];
    }
    return same.value;
}

/* Handles a message from another player: an invitation is put to the user, who joins the game it names; any other kind is
   passed on unless its sender is already on the list. */
s32 func_L00_0075CE30(s32 kind, Message *message) {
    char text[0x100];
    char password[0x10];
    s32 game;
    s32 server;
    s32 party;
    void *screen = D_00220D14;
    Peer *peer;
    s32 has_party;
    s32 join;
    s32 title;
    s32 accept;
    s32 answer;
    f32 scale;
    Predicate ask;
    s32 result = 0;

    if (kind == 1) {
        has_party = 0;
        if (func_0011D9A8(message->f1B, D_00221660, &game, &server, &party) == 3) {
            if (party == -1) {
                func_0011D920(text, (char *)func_0045E038(0x1331), message->fC);
            } else {
                has_party = 1;
                func_0011A9EC(text, (char *)func_0045E038(0x344B));
            }
            scale = 0.6f;
            title = func_0045E038(0x344C);
            accept = 1;
            ask = func_L00_00719EE8;
            answer = func_L00_00719A28(screen, title, (s32)text, 3, ask, 0, scale, 0);
            if (answer == accept) {
                join = 0;
                if (in_party()) {
                    if (is_leader()) {
                        if (has_party) {
                            title = func_0045E038(0x30FB);
                            answer = func_L00_00719A28(screen, title, func_0045E038(0x351E), 3, 0, 0, scale, 0);
                            if (answer == accept) {
                                func_L00_0070E588();
                                join = 1;
                            }
                        } else {
                            join = 1;
                        }
                    } else {
                        title = func_0045E038(0x30FD);
                        answer = func_L00_00719A28(screen, title, func_0045E038(0x351F), 3, ask, 0, scale, 0);
                        if (answer == accept) {
                            func_L00_0070F878(1);
                            join = 1;
                        }
                    }
                } else {
                    join = 1;
                }
                if (join) {
                    password[0] = 0;
                    if (message->f35 == ':') {
                        func_0011AFC8(password, message->f36, 14);
                        password[13] = 0;
                    }
                    func_L00_0070BBE0(game, server, (s32)password, 0);
                }
            }
        }
        result = 2;
    } else {
        for (peer = D_00220A10; peer != 0; peer = peer->f19C) {
            if (peer->f0 == message->f0 && peer->f8 == message->f8) {
                result = 2;
                break;
            }
        }
    }
    return result;
}
