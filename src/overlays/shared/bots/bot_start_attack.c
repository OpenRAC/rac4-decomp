#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct T1 { char _p0[0x69]; u8 f69; } T1;
extern void moby_set_state(void *, s32, s32);

/* Starts the bot state for attack type 0 to 5; does nothing for other values. */
void bot_start_attack(T1 *moby, u32 attack_type) {
    s32 state = -1;
    switch (attack_type) {
    case 0: state = 0x10; break;
    case 2: state = 0x16; break;
    case 1: state = 0x13; break;
    case 3: state = 0x18; break;
    case 4: state = 0x19; break;
    case 5: state = 0x14; break;
    }
    if (state != -1) {
        moby_set_state(moby, state, (moby->f69 == 4) ? -1 : 4);
    }
}
