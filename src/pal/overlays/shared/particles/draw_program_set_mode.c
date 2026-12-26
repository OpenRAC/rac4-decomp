#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern u16 moby_vu1_program_size_short[];
extern s32 moby_vu1_program_short[];
extern u16 D_00116200[];
extern s32 D_00116210[];
extern u16 draw_mode_program_size[];
extern s32 draw_mode_program_chain[];
extern s32 D_002223D8;
s32 draw_program_previous_mode = 0;
extern void vu1_add_data_ref(s32 word_a, s32 tag);

/* For a new mode 6, 10 or 11: pass its block and u16 tag to vu1_add_data_ref, keep the old mode in `draw_program_previous_mode`. */
void draw_program_set_mode(s32 mode) {
    if (D_002223D8 == mode) {
        return;
    }
    switch (mode) {
    case 6:
        vu1_add_data_ref((s32)moby_vu1_program_short, moby_vu1_program_size_short[0]);
        break;
    case 10:
        vu1_add_data_ref((s32)D_00116210, D_00116200[0]);
        break;
    case 11:
        vu1_add_data_ref((s32)draw_mode_program_chain, draw_mode_program_size[0]);
        break;
    default:
        return;
    }
    draw_program_previous_mode = D_002223D8;
    D_002223D8 = mode;
}
