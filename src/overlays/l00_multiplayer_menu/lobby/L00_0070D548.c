#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    u8 f4;
    s32 f8;
    s32 fC;
    u8 f10;
    u8 pad11[0xF];
    s32 f20;
    s32 f24;
    s32 f28;
} Type1;

typedef struct {
    u8 pad0[0x34];
    s32 *f34;
} Type2;

extern s32 voice_headset_is_open(void);
extern s32 timer_get_ticks(void);
extern s64 func_0012FEB0(s32, s64);
extern s32 mp_lobby_move_to_new_channel(void);

extern Type2 *mp_session;
extern s32 D_00172174[];
extern u8 mp_lobby_destination_password;
extern Type1 mp_lobby_slots[];
extern u8 mp_lobby_status_text[];
extern s32 D_003F41B8[];

s32 mp_lobby_reply_tries = 4;
u8 D_00220B0A = 0;
s32 mp_lobby_id = -1;
u8 D_00220B14 = 0;
u8 D_00220B15 = 0;
s32 mp_lobby_destination_kind = 0;
s32 mp_lobby_channel_id = -1;
s32 mp_lobby_destination_channel = -1;
s32 mp_lobby_destination_game = -1;
u8 mp_lobby_destination_locked = 0;

static __inline__ void clear_slot(Type1 *slot) {
    slot->f0 = -1;
    slot->f4 = 0;
    slot->f8 = 0;
    slot->fC = -1;
    slot->f10 = 0;
    slot->f20 = 0;
    slot->f24 = -1;
    slot->f28 = mp_lobby_reply_tries;
}

/* Makes this player the first lobby slot, empties the other four, stamps a new lobby id and
   opens the chat channel; on failure it resets the lobby state. Returns the channel result. */
s32 func_L00_0070D548(void) {
    s32 i;
    s32 result;

    mp_lobby_slots[0].f0 = *mp_session->f34;
    mp_lobby_slots[0].f4 = voice_headset_is_open() != 0;
    mp_lobby_slots[0].f8 = D_00172174[0];
    for (i = 1; i < 5; i++) {
        clear_slot(&mp_lobby_slots[i]);
    }
    mp_lobby_id = -1;
    do {
        mp_lobby_id = func_0012FEB0(timer_get_ticks(), 0x24000);
    } while (mp_lobby_id == -1);
    result = mp_lobby_move_to_new_channel();
    if (result == 0) {
        clear_slot(&mp_lobby_slots[0]);
        mp_lobby_status_text[0] = 0;
        D_00220B0A = 0;
        for (i = 4; i >= 0; i--) {
            D_003F41B8[i] = -1;
        }
        D_00220B14 = 0;
        D_00220B15 = 0;
        mp_lobby_destination_kind = 0;
        mp_lobby_channel_id = -1;
        mp_lobby_destination_channel = -1;
        mp_lobby_destination_game = -1;
        mp_lobby_id = -1;
        mp_lobby_destination_locked = 0;
        mp_lobby_destination_password = 0;
    }
    return result;
}
