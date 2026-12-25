#include "common.h"
#include "names/game.h"

extern s32 gui_screen_init(s32 *p, s32 a, s32 b, s32 c, s32 d, s32 e);
extern void func_004970A0(void);
extern u8 D_2F31A0[];
s32 D_00221530 = 0;
// Runs `gui_screen_init` once (guarded by D_00221530) and returns the address of D_2F31A0.
void *func_00497048(void) {
    if (D_00221530 == 0) {
        gui_screen_init((s32 *)D_2F31A0, 0, 0, (s32)func_004970A0, 0, 0);
        D_00221530 = 1;
    }
    return D_2F31A0;
}
