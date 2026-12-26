/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_06.h"
#include "names/levels.h"

extern void *func_L00_005DEBD0(s32, s32, s32);
extern s32 is_multiplayer;
extern s32 local_play_mode;
extern u8 *moby_array;

/* Calls the class callback of the object the path moves to get its riders and returns whether
   the required ones are on it, one or two depending on the game mode. */
s32 path_mover_has_required_riders(void *moby, u8 *vars) {
    u8 *other;
    u8 *state;
    void *class_table;

    other = moby_array;
    other = other + (*(s32 *)(vars + 4) << 8);
    class_table = func_L00_005DEBD0(*(s16 *)(other + 0xBC), 0, 0x48);
    state = (u8 *)(*(void *(**)(u8 *))((u8 *)class_table + 8))(other);
    if (is_multiplayer == 0) {
        if (local_play_mode == 0) {
            if (*(s32 *)(state + 0x2B8) != 0) goto one;
            goto zero;
        }
        if (local_play_mode == 1) {
            if (*(s32 *)(state + 0x2B8) == 0) goto zero;
            if (*(s32 *)(state + 0x2BC) != 0) goto one;
            goto zero;
        }
    }
    if (*(s32 *)(state + 0x2B8) != 0) goto one;
    if (*(s32 *)(state + 0x2BC) != 0) goto one;
zero:
    return 0;
one:
    return 1;
}
