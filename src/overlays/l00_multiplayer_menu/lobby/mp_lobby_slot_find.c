#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 id;
    u8 pad[0x28];
} LobbyPlayerSlot;

extern LobbyPlayerSlot mp_lobby_slots[];

/* Returns the lobby slot holding this player id, or -1. */
s32 mp_lobby_slot_find(s32 player_id) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (player_id == mp_lobby_slots[i].id) {
            break;
        }
    }
    return i == 5 ? -1 : i;
}
