/* cflags: -G8 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x34];
    s32 *f34;
} MpSession;

typedef struct {
    char names[0x10E / 0x10][0x10];
    u8 pad100[0xE];
    u8 state[0x66];
    s32 ids[1];
} Lobby;

extern MpSession *mp_session;
extern s32 mp_lobby_slots[];
extern Lobby *match_setup;
extern s32 mp_menu_manager;
extern s32 text_get(s32);
extern s32 libc_sprintf(char *, char *, ...);
extern s32 mp_lobby_slot_find(s32);
extern s32 mp_menu_show_message_box(s32, s32, s32, s32, s32, s32, s32, f32);
extern void net_kicked_ids_push(s32);

static inline u8 is_owner(void) {
    struct { u8 result; } p = {0};
    s32 id = *mp_session->f34;
    if (id != -1)
        p.result = id == mp_lobby_slots[0];
    return p.result;
}

static inline s32 has_player(s32 slot) {
    s32 id = match_setup->ids[slot];
    return (id == -1 ? mp_lobby_slots[0] : mp_lobby_slot_find(id)) != -1;
}

/* Asks the host to confirm removing the player in a lobby slot, then marks the slot with state 5
   and records the player id as recent. */
void mp_lobby_menu_kick_player(s32 unused, s32 slot) {
    char message[0x100];
    s32 ctx;

    if ((u8)is_owner() && has_player(slot)) {
        libc_sprintf(message, (char *)text_get(0x3100), match_setup->names[slot]);
    } else {
        libc_sprintf(message, (char *)text_get(0x3101), match_setup->names[slot]);
    }
    ctx = mp_menu_manager;
    if (mp_menu_show_message_box(ctx, text_get(0x3102), (s32)message, 3, 0, 0, 0, 0.6f) == 1) {
        match_setup->state[slot] = 5;
        net_kicked_ids_push(match_setup->ids[slot]);
    }
}
