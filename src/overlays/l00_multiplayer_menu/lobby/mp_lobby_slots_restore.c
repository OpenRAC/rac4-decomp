#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    u8 pad[0x28];
} LobbyPlayerSlot;

extern LobbyPlayerSlot mp_lobby_slots[];
extern s32 online_session_state_short[];
extern s32 mp_lobby_id;

// Copies five words from `online_session_state_short` + 0x1FC into `mp_lobby_slots` at a 0x2C-byte stride, then stores the word at `online_session_state_short` + 0x214 into `mp_lobby_id`.
void mp_lobby_slots_restore(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        mp_lobby_slots[i].f0 = online_session_state_short[127 + i];
    }
    mp_lobby_id = online_session_state_short[133];
}
