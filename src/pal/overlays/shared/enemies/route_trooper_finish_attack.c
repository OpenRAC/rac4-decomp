/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#define M2C_FIELD(base, kind, offset) (*(kind)((u8 *)(base) + (offset)))

void moby_release_attack_slot(void *);
s64 route_trooper_choose_next_state(void *arg0);
void route_trooper_finish_attack(void *arg0) {
    u8 temp_7;
    void *temp_6;

    temp_6 = M2C_FIELD(arg0, void **, 0xAC);
    temp_7 = M2C_FIELD(temp_6, u8 *, 0x687);
    M2C_FIELD(temp_6, s16 *, 0x67C) = 0x11;
    M2C_FIELD(temp_6, s16 *, 0x67E) = -1;
    M2C_FIELD(temp_6, s32 *, 0x50) = (s32) (M2C_FIELD(temp_6, s32 *, 0x50) | 0x40);
    if (temp_7 < 0xFFU) {
        M2C_FIELD(temp_6, u8 *, 0x687) = (u8) (temp_7 + 1);
    }
    moby_release_attack_slot(arg0);
    route_trooper_choose_next_state(arg0);
}
