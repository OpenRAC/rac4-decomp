#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern s32 is_online_game;
extern u8 D_001170D0[];
extern s32 transition_header_index[];
extern s32 level_load_state[];

s32 D_002209FC = 0;

void vif0_send_chain_once(s32 arg0);
void transition_sound_play(s32 arg0);
void level_header_load_entry(s32 arg0);
void transition_scene_apply_camera(void);
void transition_scene_mobys_update(void);

s32 transition_scene_advance(void)
{
    s32 result;

    vif0_send_chain_once((s32)D_001170D0);
    if (is_online_game == 1) {
        return 0;
    }
    result = 0;
    level_load_state[0x1E]++;
    level_load_state[0x1D]++;
    if (level_load_state[0x1D] == 1) {
        transition_sound_play(transition_header_index[0]);
    }
    if (*(s16 *)&level_load_state[0x20] >= level_load_state[0x1D]) {
        if (level_load_state[0x1E] >= 0x50) {
            level_load_state[0x1F]++;
            level_header_load_entry(level_load_state[0x1F]);
        }
        transition_scene_apply_camera();
        transition_scene_mobys_update();
    } else {
        result = 1;
        D_002209FC++;
    }
    return result;
}
