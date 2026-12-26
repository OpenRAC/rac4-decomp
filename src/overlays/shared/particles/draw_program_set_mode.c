#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 D_002222D8;
s32 draw_program_previous_mode = 0;
extern u16 moby_vu1_program_size_short[];
extern u8 moby_vu1_program_short[];
extern u16 water_vu1_program_size_short[];
extern u8 water_vu1_program_short[];
extern u16 draw_mode_program_size[];
extern u8 draw_mode_program_chain[];
void func_L00_006790F8(void *, s32);

// Load the data set for a mode when it changes, and remember the previous mode.
void draw_program_set_mode(s32 mode) {
    if (D_002222D8 == mode) {
        return;
    }
    switch (mode) {
    case 6:
        func_L00_006790F8(moby_vu1_program_short, moby_vu1_program_size_short[0]);
        break;
    case 10:
        func_L00_006790F8(water_vu1_program_short, water_vu1_program_size_short[0]);
        break;
    case 11:
        func_L00_006790F8(draw_mode_program_chain, draw_mode_program_size[0]);
        break;
    default:
        return;
    }
    draw_program_previous_mode = D_002222D8;
    D_002222D8 = mode;
}
