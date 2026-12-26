/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 trooper_randomize_look();
s32 moby_set_state_level(s32, s32, s32);

/* Calls `trooper_randomize_look`, then sets state 1. */
void func_L01_004C2760(s32 moby) {
    trooper_randomize_look();
    moby_set_state_level(moby, 1, -1);
}
