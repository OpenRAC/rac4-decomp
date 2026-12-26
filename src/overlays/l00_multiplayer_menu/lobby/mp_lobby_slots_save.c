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
s32 mp_lobby_id = 0;
s32 mp_lobby_channel_id = 0;

// Copies five words from `mp_lobby_slots` at a 0x2C-byte stride into `online_session_state_short` + 0x1FC,
// then sets the last two words from `mp_lobby_id` and `mp_lobby_channel_id`.
void mp_lobby_slots_save(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        online_session_state_short[127 + i] = mp_lobby_slots[i].f0;
    }
    online_session_state_short[133] = mp_lobby_id;
    online_session_state_short[132] = mp_lobby_channel_id;
}
