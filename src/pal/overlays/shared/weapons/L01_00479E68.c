#include "common.h"
#include "names/pal/level_01.h"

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

extern Game D_001721E0;
extern s32 D_0039D140[][6];
extern Slot rocket_slot_reservations[];

/* Picks the first of the local player's six slots that is empty and not reserved within the last
   2000 time units, reserves it and returns it; -1 when none. */
s32 func_L01_00479E68(void) {
    s32 *row;
    s32 i;
    s32 j;

    row = D_0039D140[D_001721E0.f10];
    for (i = 0; i < 6; i++) {
        if (row[i] == 0) {
            for (j = 0; j < 8; j++) {
                if (rocket_slot_reservations[j].slot == i) {
                    if (D_001721E0.f218 - 2000 < rocket_slot_reservations[j].time) {
                        break;
                    }
                    rocket_slot_reservations[j].slot = -1;
                }
            }
            if (j >= 8) {
                for (j = 0; j < 8; j++) {
                    if (rocket_slot_reservations[j].slot == -1) {
                        rocket_slot_reservations[j].slot = i;
                        rocket_slot_reservations[j].time = D_001721E0.f218;
                        break;
                    }
                }
                return i;
            }
        }
    }
    return -1;
}
