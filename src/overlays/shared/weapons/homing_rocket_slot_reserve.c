#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Prof {
    u8 pad0[0x10];
    s32 player_index;
    u8 pad14[0x218 - 0x14];
    s32 time;
} Prof;

typedef struct Row {
    s32 v[6];
} Row;

typedef struct Slot {
    s32 slot;
    s32 time;
} Slot;

extern Prof online_session_state;
extern Row rocket_slots[];
extern Slot rocket_slot_reservations[];

/* Picks the first of the local player's six slots that is empty and not reserved within the last
   2000 time units, reserves it and returns it; -1 when none. */
s32 homing_rocket_slot_reserve(void) {
    s32 *slots = rocket_slots[online_session_state.player_index].v;
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        if (slots[i] != 0) {
            continue;
        }
        for (j = 0; j < 8; j++) {
            if (rocket_slot_reservations[j].slot == i) {
                if (online_session_state.time - 2000 < rocket_slot_reservations[j].time) {
                    break;
                }
                rocket_slot_reservations[j].slot = -1;
            }
        }
        if (j < 8) {
            continue;
        }
        for (j = 0; j < 8; j++) {
            if (rocket_slot_reservations[j].slot == -1) {
                rocket_slot_reservations[j].slot = i;
                rocket_slot_reservations[j].time = online_session_state.time;
                break;
            }
        }
        return i;
    }
    return -1;
}
