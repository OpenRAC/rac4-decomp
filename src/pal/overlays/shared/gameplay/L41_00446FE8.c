#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern u8 *match_rules;

extern void moby_delete_pal(u8 *);
extern void func_00474368(u8 *, s32, s32);
extern s32 timer_tick_seconds(void *);
extern void moby_group_add_by_key(u8 *, s32);

// State 0: deletes the object unless one of two bytes of `match_rules` is set, else shows it and sets
// state 1. State 1: when the timer at +0x44 of its block runs out, calls `moby_group_add_by_key` with
// +0x40 and restarts the timer at 8.666667.
void func_L41_00446FE8(u8 *arg0) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);

    switch (arg0[0x20]) {
    case 0:
        if (match_rules[9] == 0 && match_rules[0x2F] == 0) {
            moby_delete_pal(arg0);
            break;
        }
        arg0[0x30] = 0xFF;
        func_00474368(arg0, 1, -1);
        break;
    case 1:
        if (timer_tick_seconds(vars + 0x44) != 0) {
            moby_group_add_by_key(arg0, *(s32 *)(vars + 0x40));
            *(f32 *)(vars + 0x44) = 8.666667f;
        }
        break;
    }
}
