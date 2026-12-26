#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x460];
    s32 f460;
    u8 pad464[0x470 - 0x464];
} Camera;
extern u8 cameras_short[];

typedef struct {
    u8 pad0[0x3C];
    void (*set_state)(u8 *, s32, s32, s32, s32);
    u8 pad40[0xC];
    s32 (*get_player_index)(u8 *);
} HeroMethods;

/* Returns 1 when the hero's z is more than 0.4 above the height at +0x2E0. */
static inline s32 past_height(u8 *hero) {
    f32 limit = *(f32 *)(hero + 0x2E0);
    f32 height = *(f32 *)(hero + 0xA8);

    /* do-while(0): keeps the constant's load after both field loads, as retail has it. */
    do {
        limit += 0.4f;
    } while (0);
    if (!(height > limit)) {
        return 0;
    }
    return 1;
}

/* In state type 0x11, once the hero is more than 0.4 above the height at +0x2E0, clears a word
   in the local player's table entry, switches to state 6 and returns 1. */
s32 hero_leave_state_type_11_above_height(u8 *hero) {
    if (*(s32 *)(hero + 0x25D4) == 0x11) {
        u8 above = past_height(hero);

        if (above) {
            if (hero[0x266D] != 0) {
                ((Camera *)((*(HeroMethods **)(hero + 0x14))->get_player_index(hero) * 0x470 + (u32)cameras_short))->f460 = 0;
            }
            (*(HeroMethods **)(hero + 0x14))->set_state(hero, 6, 1, 0, 1);
            return 1;
        }
    }
    return 0;
}
