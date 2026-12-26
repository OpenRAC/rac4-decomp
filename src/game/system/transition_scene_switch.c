#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

s32 level_header_load_entry(s32);
s32 transition_scene_load_tracks();
s32 transition_scene_mobys_update();
extern s32 transition_header_index_short_view[];
#define D_1DFC54 (D_1DFC54_[0])

/* Switches to another transition scene and places its objects right away. */
void transition_scene_switch(s32 header_index) {
    transition_scene_load_tracks();
    transition_header_index = header_index;
    level_header_load_entry(0);
    transition_scene_mobys_update();
}
