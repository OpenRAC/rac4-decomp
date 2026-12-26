#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    u8 f4;
    s32 f8;
    s32 fC;
    char name[0x10];
    s32 f20;
    s32 f24;
    s32 f28;
} LobbySlot;

extern char *libc_strcpy(char *, char *);
extern LobbySlot mp_lobby_slots[];
extern u8 mp_lobby_dropped_names[][0xF];
s32 mp_lobby_reply_tries[1] = {4};

static __inline__ void reset_slot(LobbySlot *p) {
    p->f0 = -1;
    p->f4 = 0;
    p->f8 = 0;
    p->fC = -1;
    p->name[0] = 0;
    p->f20 = 0;
    p->f24 = -1;
    p->f28 = mp_lobby_reply_tries[0];
}

/* Saves the name of the player in the first free entry of the dropped names list and empties
   their slot. Returns 0. */
s32 mp_lobby_drop_player(s32 player_id) {
    s32 i;
    s32 j;
    s32 found;
    s32 result;

    for (i = 0; i < 5; i++) {
        if (player_id == mp_lobby_slots[i].f0) {
            break;
        }
    }
    result = -1;
    found = (i == 5) ? -1 : i;
    if (found != result) {
        for (j = 0; j < 5; j++) {
            if (mp_lobby_dropped_names[j][0] == 0) {
                libc_strcpy((char *)mp_lobby_dropped_names[j], mp_lobby_slots[found].name);
                break;
            }
        }

        reset_slot(&mp_lobby_slots[found]);
    }
    result = 0;
    return result;
}
