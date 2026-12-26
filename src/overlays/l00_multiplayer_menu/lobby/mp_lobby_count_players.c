#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct LobbySlot {
    s32 player_id;
    s32 f4;
    s32 local_players;
    char pad[0x20];
} LobbySlot;

extern LobbySlot mp_lobby_slots[];

/* Sums f8 over the five entries whose f0 is not -1. */
s32 mp_lobby_count_players(void) {
    LobbySlot *p;
    s32 sum;

    sum = 0;
    p = mp_lobby_slots;
    do {
        if (p->player_id != -1) {
            sum += p->local_players;
        }
        p++;
    } while ((s32)p < (s32)(mp_lobby_slots + 5));
    return sum;
}
