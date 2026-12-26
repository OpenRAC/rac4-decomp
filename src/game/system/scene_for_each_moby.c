#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { u8 p0[0x84]; s16 n; u8 p1[0x1F0 - 0x86]; void *slot[1]; } LevelLoadState;
extern LevelLoadState level_load_state;
extern u32 moby_array;
extern u32 moby_list_start;

/* from rac3-decomp's func_003BE308 */
void scene_for_each_moby(void (*cb)(void *)) {
    u32 p;
    s32 i;
    for (p = moby_array; p != moby_list_start; p += 0x100) {
        cb((void *)p);
    }
    for (i = 0; i < level_load_state.n; i++) {
        if (level_load_state.slot[i] != 0) {
            cb(level_load_state.slot[i]);
        }
    }
}
