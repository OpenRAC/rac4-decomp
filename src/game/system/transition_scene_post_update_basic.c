#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x74];
    s32 elapsed_frames;
    u8 pad78[8];
    s16 frame_count;
} LevelLoadState;

extern u8 transition_scene_finished_flags[2];
extern LevelLoadState level_load_state[];
extern void transition_scene_free_mobys(void);
extern s32 transition_scene_get_end_count(void);
extern void pending_tip_show(void);
extern void screen_fade_update(s32, s32, s32, s32);

/* Refresh the enabled display path and apply the current dimensions. */
void transition_scene_post_update_basic(void)
{
    if (transition_scene_finished_flags[0]) {
        s32 enabled = 1;

        transition_scene_free_mobys();
        if (transition_scene_get_end_count() == enabled)
            pending_tip_show();
        if (!transition_scene_finished_flags[1])
            transition_scene_finished_flags[1] = enabled;
    }

    screen_fade_update(level_load_state->elapsed_frames, level_load_state->frame_count, 15, 15);
}
