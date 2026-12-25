#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void func_00498CF8(void);
extern s32 gui_context_current(void);
extern void func_0049B2F8(s32, s32);
extern s32 current_challenge_index;
extern u8 D_0021F93B;
extern u8 D_0021F8E8;
extern u8 D_0021F939;
extern u8 D_0021F93A;
extern u8 D_0021F938;

/* Unless `current_challenge_index` is -1: calls func_00498CF8, clears five flag bytes and calls func_0049B2F8(`gui_context_current`(), -1). */
void func_004CF040(void) {
    if (current_challenge_index != -1) {
        func_00498CF8();
        D_0021F93B = 0;
        D_0021F8E8 = 0;
        D_0021F939 = 0;
        D_0021F93A = 0;
        D_0021F938 = 0;
        func_0049B2F8(gui_context_current(), -1);
    }
}
