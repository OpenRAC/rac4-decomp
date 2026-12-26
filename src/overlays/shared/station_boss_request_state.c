#include "common.h"
#include "names/levels.h"

extern void station_boss_enter_state(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 station_boss_choose_attack_state(void *arg0, s32 arg1, s32 arg2);

// If the pending-request lookup comes back empty, ask the parent to release this item.
void station_boss_request_state(void *arg0, s32 arg1) {
    if (station_boss_choose_attack_state(arg0, arg1, 0) == 0) {
        station_boss_enter_state(arg0, arg1, -1, 0);
    }
}
