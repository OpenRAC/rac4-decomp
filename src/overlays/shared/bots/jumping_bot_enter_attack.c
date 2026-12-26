#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005F6AE0(void *, s32, void *, s32, s32, s32, f32);
extern void jumping_bot_chain_second_attack_action(void);
extern void func_004699E0(void);
extern void moby_set_state_level(void *, s32, s32);

// Select the callback and update state based on the event code.
void jumping_bot_enter_attack(void *object, s32 event) {
    s32 state;
    s32 field;

    switch (event) {
    case 0:
        field = *(u8 *)((u8 *)object + 0x69) ^ 4;
        state = 4;
        if (field == 0) state = -1;
        moby_set_state_level(object, 0xF, state);
        return;
    case 1:
        func_L00_005F6AE0(object, 6, jumping_bot_chain_second_attack_action, 0, 0, 0, 0.0f);
        moby_set_state_level(object, 0x11, (*(u8 *)((u8 *)object + 0x69) ^ 4) == 0 ? -1 : 4);
        return;
    case 2:
        func_L00_005F6AE0(object, 9, func_004699E0, 0, 0, 0, 0.0f);
        moby_set_state_level(object, 0x12, (*(u8 *)((u8 *)object + 0x69) ^ 4) == 0 ? -1 : 4);
        return;
    case 3:
        field = *(u8 *)((u8 *)object + 0x69) ^ 4;
        state = 4;
        if (field == 0) state = -1;
        moby_set_state_level(object, 0x13, state);
        return;
    }
}
