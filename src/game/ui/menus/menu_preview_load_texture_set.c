#include "common.h"
#include "names/game.h"

extern void func_00462080(s32 arg0);
extern s32 D_1DFCA0_[];
#define D_1DFCA0 (D_1DFCA0_[0])

// Call func_00462080 with arg1 unless arg1 already equals D_1DFCA0.
void menu_preview_load_texture_set(s32 arg0, s32 arg1) {
    if (D_1DFCA0 != arg1) {
        func_00462080(arg1);
    }
}
