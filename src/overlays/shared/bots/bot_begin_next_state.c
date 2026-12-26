#include "common.h"
#include "names/levels.h"

extern void func_005A2DC8(void *);
extern void bot_reset_mode(void *);
extern void bot_choose_next_state(void *);
extern s32 bot_can_use_default_mode(void *);
extern s32 encounter_refund_reinforcement(void *);

// Sets the linked halfwords at +0x60E (60) and +0x610 (-1), clears +0x61E, calls func_005A2DC8,
// `encounter_refund_reinforcement` and `bot_choose_next_state`, and in state 5 (or 4 when `bot_can_use_default_mode` agrees)
// calls `bot_reset_mode`.
void bot_begin_next_state(u8 *arg0) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);
    u8 state;

    *(s16 *)(vars + 0x60E) = 0x3C;
    *(s16 *)(vars + 0x610) = -1;
    vars[0x61E] = 0;
    func_005A2DC8(arg0);
    encounter_refund_reinforcement(arg0);
    bot_choose_next_state(arg0);
    state = arg0[0x67];
    if (state == 5 || (state == 4 && bot_can_use_default_mode(arg0) != 0)) {
        bot_reset_mode(arg0);
    }
}
