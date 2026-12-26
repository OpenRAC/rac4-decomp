#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x204];
    s32 f218;
} Game;

typedef struct {
    s32 slot;
    s32 time;
} Slot;

extern Game online_session_state_pal;
extern s32 rocket_slots[][6];
extern Slot rocket_slot_reservations[];

/* Picks the first of the local player's six slots that is empty and not reserved within the last
   2000 time units, reserves it and returns it; -1 when none. */
s32 homing_rocket_slot_reserve(void) {
    s32 *row;
    s32 i;
    s32 j;

    row = rocket_slots[online_session_state_pal.f10];
    for (i = 0; i < 6; i++) {
        if (row[i] == 0) {
            for (j = 0; j < 8; j++) {
                if (rocket_slot_reservations[j].slot == i) {
                    if (online_session_state_pal.f218 - 2000 < rocket_slot_reservations[j].time) {
                        break;
                    }
                    rocket_slot_reservations[j].slot = -1;
                }
            }
            if (j >= 8) {
                for (j = 0; j < 8; j++) {
                    if (rocket_slot_reservations[j].slot == -1) {
                        rocket_slot_reservations[j].slot = i;
                        rocket_slot_reservations[j].time = online_session_state_pal.f218;
                        break;
                    }
                }
                return i;
            }
        }
    }
    return -1;
}
