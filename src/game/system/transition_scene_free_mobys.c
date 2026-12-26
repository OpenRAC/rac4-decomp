#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct SceneMoby {
    u8 pad0[0xAC];
    s32 fAC;
} SceneMoby;

typedef struct LevelLoadState {
    u8 pad0[0x84];
    s16 moby_count;
    u8 pad86[0x1F0 - 0x86];
    SceneMoby *mobys[1];
} LevelLoadState;

extern LevelLoadState level_load_state;

extern void moby_delete(SceneMoby *arg0);

/* Destroys every object of the transition scene and clears its list. */
void transition_scene_free_mobys(void) {
    s32 i;
    SceneMoby *moby;

    for (i = 0; i < level_load_state.moby_count; i++) {
        moby = level_load_state.mobys[i];
        if (moby != 0) {
            moby->fAC = 0;
            moby_delete(moby);
            level_load_state.mobys[i] = 0;
        }
    }
}
