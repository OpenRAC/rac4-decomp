#include "pal/menu_selection_0030A260.h"

extern s32 func_00505B20(void);

void func_004B9A10(s32 arg0) {
    PalResidentOptionState *state = pal_resident_option_state(func_00505B20());
    u32 direction = 0xFFFFFFFF;

    if (arg0 == 0) {
        direction = 1;
    }
    D_L00_004CA688[state->selected].action((s32)direction);
}
