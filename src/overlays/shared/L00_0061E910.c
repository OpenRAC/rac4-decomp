#include "common.h"
#include "names/game.h"

extern s32 gui_screen_init(s32 *p, s32 a, s32 b, s32 c, s32 d, s32 e);
extern void func_L00_0061E968(void);
extern u8 D_2F8FA0[];
s32 D_002225C0 = 0;
// Runs `gui_screen_init` once (guarded by D_002225C0) and returns the level table.
void *func_L00_0061E910(void) {
    if (D_002225C0 == 0) {
        gui_screen_init((s32 *)D_2F8FA0, 0, 0, (s32)func_L00_0061E968, 0, 0);
        D_002225C0 = 1;
    }
    return D_2F8FA0;
}
