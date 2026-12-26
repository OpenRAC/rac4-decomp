#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct { s32 id; s32 time; } HomingRocketSlot;
typedef struct { u8 pad[0x218]; s32 f218; } OnlineSessionClock;
extern HomingRocketSlot D_004AB6D0[];
extern OnlineSessionClock online_session_state;

/* Expires the first of the eight entries of D_004AB6D0 with this id whose time is past the clock word at +0x218 of `online_session_state` minus 2000: its id becomes -1. */
void homing_rocket_slot_unreserve_level(s32 id) {
    HomingRocketSlot *e = D_004AB6D0;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (e->id == id && online_session_state.f218 - 2000 < e->time) {
            e->id = -1;
            return;
        }
        e++;
    }
}
