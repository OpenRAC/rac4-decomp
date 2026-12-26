/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
extern void moby_start_action_pal(u8 *, s32, void *, s32, s32, s32, f32);
extern void func_L01_00591BD8(u8 *, s32, s32);
extern void jumping_bot_next_attack(u8 *);
s32 jumping_bot_attack_end_action(u8 *arg0, s32 arg1) {
    u8 *p = *(u8 **)(arg0 + 0xAC);
    if (arg1 == 4) {
        if (p[0x504]) {
            moby_start_action_pal(arg0, 11, 0, 0, 0, 0, 0.0f);
            func_L01_00591BD8(arg0, 24, -1);
        } else {
            jumping_bot_next_attack(arg0);
        }
    }
    return 1;
}
