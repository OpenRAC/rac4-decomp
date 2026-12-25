#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 is_online_game;
extern u8 D_001170D0[];
extern s32 D_001DFCD4[];
extern s32 level_load_state[];

s32 D_002209FC = 0;

void func_004E8378(s32 arg0);
void func_004F3640(s32 arg0);
void func_00464878(s32 arg0);
void func_004F5808(void);
void transition_scene_mobys_update(void);

s32 func_004F5DA8(void)
{
    s32 result;

    func_004E8378((s32)D_001170D0);
    if (is_online_game == 1) {
        return 0;
    }
    result = 0;
    level_load_state[0x1E]++;
    level_load_state[0x1D]++;
    if (level_load_state[0x1D] == 1) {
        func_004F3640(D_001DFCD4[0]);
    }
    if (*(s16 *)&level_load_state[0x20] >= level_load_state[0x1D]) {
        if (level_load_state[0x1E] >= 0x50) {
            level_load_state[0x1F]++;
            func_00464878(level_load_state[0x1F]);
        }
        func_004F5808();
        transition_scene_mobys_update();
    } else {
        result = 1;
        D_002209FC++;
    }
    return result;
}
