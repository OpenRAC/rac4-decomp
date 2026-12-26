#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Roster {
    char name[10][16];
    char tag[10][8];
    u8 xF0[10];
    u8 xFA[10];
    u8 pad104[0xA];
    u8 x10E[10];
} Roster;

typedef struct Msg {
    s32 id;
    u8 b;
    u8 a;
    u8 c;
    char name[0x10];
    char tag[0x5];
    u8 pad1C[0x4];
} Msg;

typedef struct Profile {
    u8 pad0[0x8];
    s32 x8;
    u8 padC[0x248];
    s32 x254;
    s32 x258;
    u8 pad25C[0x59C];
    u8 x7F8;
} Profile;

extern Roster *D_L00_0021E070;
extern Profile online_session_state_pal;
extern s32 mp_room_slot_message_type;
extern s32 net_is_game_creator(void);
extern char *libc_strncpy(char *, char *, s32);
extern void dme_send_app(s32, s32, s32, s32, s32, Msg *);

// Stores the name, a 4-character tag and three values of entry id in the
// table at D_L00_0021E070 when `net_is_game_creator` says so; otherwise sends them as a
// 0x20-byte message.
// Always returns 1.
s32 mp_room_slot_update(s32 arg0, s32 id, char *name, s32 a, s32 b, s32 c, char *tag)
{
    Msg m;

    if (net_is_game_creator()) {
        libc_strncpy(D_L00_0021E070->name[id], name, 16);
        D_L00_0021E070->name[id][15] = 0;
        D_L00_0021E070->tag[id][0] = 0;
        if (tag) {
            libc_strncpy(D_L00_0021E070->tag[id], tag, 4);
            D_L00_0021E070->tag[id][4] = 0;
        }
        D_L00_0021E070->xFA[id] = b;
        D_L00_0021E070->xF0[id] = a;
        D_L00_0021E070->x10E[id] = c;
    } else {
        m.c = c;
        m.id = id;
        m.a = a;
        m.b = b;
        libc_strncpy(m.name, name, 16);
        m.name[15] = 0;
        libc_strncpy(m.tag, tag, 4);
        m.tag[4] = 0;
        if (online_session_state_pal.x258 == 0) {
            dme_send_app(online_session_state_pal.x7F8 | 0x50, online_session_state_pal.x8, online_session_state_pal.x254, mp_room_slot_message_type, sizeof(Msg), &m);
        }
    }
    return 1;
}
