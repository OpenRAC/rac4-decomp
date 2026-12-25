#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void func_00464038(int index);
extern void func_004E7450(u8 *);
extern void func_004F25D8(s32 arg0);
extern void func_004F47A0();
extern void transition_scene_mobys_update();
extern s32 D_001170D0[];
extern s32 is_online_game;
extern s32 D_1DFC54[];
extern u8 D_237000[];
s32 transition_scene_end_count = 0;

/* Advances the transition scene by a frame: starts its sound on the first one, loads later
   headers and updates its objects. Returns 1 once the scene's length has passed. */
s32 func_004F4D28(void) {
    s32 finished;
    u8 *scene;
    s32 frame;
    s32 header_index;

    func_004E7450(D_001170D0);
    if (is_online_game == 1) {
        return 0;
    }
    finished = 0;
    scene = D_237000;
    *(s32 *)(scene + 0x78) = *(s32 *)(scene + 0x78) + 1;
    frame = *(s32 *)(scene + 0x74) + 1;
    *(s32 *)(scene + 0x74) = frame;
    if (frame == 1) {
        func_004F25D8(D_1DFC54[0]);
    }
    if (*(s16 *)(scene + 0x80) >= *(s32 *)(scene + 0x74)) {
        if (*(s32 *)(scene + 0x78) >= 0x60) {
            header_index = *(s32 *)(scene + 0x7C) + 1;
            *(s32 *)(scene + 0x7C) = header_index;
            func_00464038(header_index);
        }
        func_004F47A0();
        transition_scene_mobys_update();
    } else {
        finished = 1;
        transition_scene_end_count = transition_scene_end_count + 1;
    }
    return finished;
}
