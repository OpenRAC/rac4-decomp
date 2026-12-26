#include "common.h"
#include "names/pal/level_02.h"

extern s32 is_multiplayer;
extern s32 local_play_mode;

s32 func_L02_004050F8(void *arg0) {
    void *temp_a0;

    temp_a0 = (*(void **)((s8 *)(arg0) + (0xAC)));
    if ((is_multiplayer == 0) && (local_play_mode == 1) && ((*(s32 *)((s8 *)(temp_a0) + (0x58))) == 0x1F7)) {
        return 1;
    }
    return (*(s32 *)((s8 *)(temp_a0) + (4))) >= (*(s32 *)((s8 *)(temp_a0) + (0x54)));
}
