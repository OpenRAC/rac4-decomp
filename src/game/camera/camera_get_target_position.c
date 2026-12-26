#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef unsigned int u128 __attribute__((mode(TI)));

extern u128 camera_state_target_positions[];

/* Loads a 128-bit value from `camera_state_target_positions` at an offset calculated from arg0. */
void camera_get_target_position(void *arg0, u128 *arg1) {
    s32 index = *(s32 *)(arg0 + 0x94);
    *arg1 = *(u128 *)((u8 *)camera_state_target_positions + index * 0x470);
}
