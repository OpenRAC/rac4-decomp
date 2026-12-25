#include "common.h"
#include "names/game.h"

s32 func_00464038(s32);
s32 func_004F3468();
s32 transition_scene_mobys_update();
extern s32 D_1DFC54_[];
#define D_1DFC54 (D_1DFC54_[0])

/* Switches to another transition scene and places its objects right away. */
void func_004F4FB0(s32 header_index) {
    func_004F3468();
    D_1DFC54 = header_index;
    func_00464038(0);
    transition_scene_mobys_update();
}
