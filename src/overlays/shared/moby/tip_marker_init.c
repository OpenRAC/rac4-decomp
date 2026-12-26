/* cflags: -O2 -G8 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_00585D88(void *);
extern s32 func_00653498(void);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern s32 current_mission;
extern s32 current_level;
extern u8 *moby_array;
extern u32 tip_seen_bits[];
extern u8 level_progress[];

/* Sets up a marker moby of state 0: if its number is set in the `tip_seen_bits` bit array and its
   level record allows, it goes to state 3, otherwise to state 1. Returns 1, or 0 if already set
   up. */
s32 tip_marker_init(u8 *moby) {
    u8 *vars;
    s32 number;
    if (moby[0x20] != 0) return 0;
    vars = *(u8 **)(moby + 0xAC);
    moby[0x30] = 0xFF;
    number = *(s32 *)(vars + 0x6C);
    if ((tip_seen_bits[(u32)number >> 5] & (1 << (number & 0x1F))) && vars[0x71] == 0
        && (vars[0x7C] == 0
            || level_progress[current_mission * 0xC + ((current_level - 1) % 20) * 0x304 + 9] == 0)) {
        vars[0x7F] = 1;
        vars[0x7E] = 1;
        moby_set_state_level(moby, 3, -1);
        return 1;
    }
    if (*(s32 *)(vars + 0x78) != -1) {
        *(u8 **)(vars + 0x84) = moby_array + (*(s32 *)(vars + 0x78) << 8);
    }
    if (*(s32 *)(vars + 0x88) == -1) {
        moby_set_state_level(moby, 1, -1);
        return 1;
    }
    if (func_00653498() == *(s32 *)(vars + 0x88)) {
        func_00585D88(moby);
    }
    moby_set_state_level(moby, 1, -1);
    return 1;
}
