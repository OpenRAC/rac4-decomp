#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void level_header_load_entry(int index);
extern void vif0_send_chain_once(u8 *);
extern void transition_sound_play(s32 arg0);
extern void transition_scene_apply_camera();
extern void transition_scene_mobys_update();
extern s32 D_001170D0[];
extern s32 is_online_game;
extern s32 transition_header_index[];
extern u8 level_load_state_short[];
s32 transition_scene_end_count = 0;

/* Advances the transition scene by a frame: starts its sound on the first one, loads later
   headers and updates its objects. Returns 1 once the scene's length has passed. */
s32 transition_scene_advance(void) {
    s32 finished;
    u8 *scene;
    s32 frame;
    s32 header_index;

    vif0_send_chain_once(D_001170D0);
    if (is_online_game == 1) {
        return 0;
    }
    finished = 0;
    scene = level_load_state_short;
    *(s32 *)(scene + 0x78) = *(s32 *)(scene + 0x78) + 1;
    frame = *(s32 *)(scene + 0x74) + 1;
    *(s32 *)(scene + 0x74) = frame;
    if (frame == 1) {
        transition_sound_play(transition_header_index[0]);
    }
    if (*(s16 *)(scene + 0x80) >= *(s32 *)(scene + 0x74)) {
        if (*(s32 *)(scene + 0x78) >= 0x60) {
            header_index = *(s32 *)(scene + 0x7C) + 1;
            *(s32 *)(scene + 0x7C) = header_index;
            level_header_load_entry(header_index);
        }
        transition_scene_apply_camera();
        transition_scene_mobys_update();
    } else {
        finished = 1;
        transition_scene_end_count = transition_scene_end_count + 1;
    }
    return finished;
}
