#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"

extern s32 lift_split_screen_players_same_side();
extern void *hero_list_short[];

// Scans the ten slots of `hero_list_short`: a slot holding an object whose 0x2F0 word is set gives 1 when its 0x2EC word equals moby, else 0; the first value that differs from the call's result is returned, else that result.
s32 func_L05_003E4078(s32 moby) {
    s32 other_result;
    s32 i;
    s32 on_lift;
    s32 ground;
    void **slot;
    u8 *player;

    other_result = lift_split_screen_players_same_side();
    i = 0;
    slot = hero_list_short;
    player = hero_list_short[0];
    do {
        if (player != NULL) {
            on_lift = 0;
            if (*(s32 *)(player + 0x2F0) != 0) {
                ground = *(s32 *)(player + 0x2EC);
                if ((ground ^ moby) == 0) {
                    on_lift = 1;
                }
            }
            if (on_lift != other_result) {
                return on_lift;
            }
        }
        slot++;
        i++;
        player = *slot;
    } while (i < 10);
    return other_result;
}
