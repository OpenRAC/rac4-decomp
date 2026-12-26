#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_L00_006EC390(s32 *, void *, s32);
extern void node_respawn_defenses(u8 *);
extern void node_hide(void *, s32);
extern void node_hide_or_spawn_drop_beam(u8 *object);
extern void node_restore_state(u8 *);
extern u8 *match_rules;

// Handle a message (type in the low 4 bits of *msg) for the object's state block (+0xAC).
void node_handle_net_event(u8 *object, s32 *msg) {
    u8 *state = *(u8 **)(object + 0xAC);
    switch (*msg & 0xF) {
    case 0:
        *(s32 *)(state + 0x2E0) = 1;
        func_L00_006EC390(msg, state + 0x2D8, 4);
        break;
    case 1:
        *(s32 *)(state + 0x2E0) = 1;
        node_respawn_defenses(object);
        state[0x2DC] |= 1;
        break;
    case 2:
        *(s32 *)(state + 0x2E0) = 1;
        state[0x2DC] |= 2;
        break;
    case 3:
        *(s32 *)(state + 0x2E0) = 1;
        node_respawn_defenses(object);
        state[0x2DC] |= 4;
        break;
    case 4:
        *(s32 *)(state + 0x2E0) = 1;
        state[0x2DC] |= 8;
        break;
    case 5:
        *(s32 *)(state + 0x2E0) = 1;
        state[0x2DC] |= 0x10;
        break;
    case 6:
        *(s32 *)(state + 0x2E0) = 1;
        node_respawn_defenses(object);
        break;
    case 7:
        *(s32 *)(state + 0x2E0) = 1;
        func_L00_006EC390(msg, state + 0x2DD, 1);
        node_hide_or_spawn_drop_beam(object);
        break;
    case 8:
        *(s32 *)(state + 0x2E0) = 1;
        func_L00_006EC390(msg, state + 0x2E7, 1);
        func_L00_006EC390(msg, state + 0x2E4, 1);
        node_restore_state(object);
        break;
    case 9:
        *(s32 *)(state + 0x2E0) = 1;
        node_hide(object, 1);
        state[0x2DF] = 1;
        if (*(s8 *)(match_rules + 0x23) != 0 && state[0x2DD] == 0) {
            state[0x2DD] = 1;
            node_hide_or_spawn_drop_beam(object);
        }
        break;
    }
}
