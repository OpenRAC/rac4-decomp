#include "common.h"
#include "names/pal/level_00.h"

extern s32 mp_menu_manager;
extern s32 D_00171DC4[];
extern s32 D_L00_00221484;
s32 D_00221494 = 0;

extern void func_L00_007697C0(s32 id);
extern s32 func_0045E850(s32 id);
extern s32 func_L00_0071D890(s32 a0, s32 a1, s32 text, s32 a3, f32 scale, s32 t0, s32 t1, s32 t2);

s32 func_L00_00757C28(void) {
    func_L00_007697C0(0x6C);
    if (func_L00_0071D890(mp_menu_manager, 0, func_0045E850(0x1CAA), 3, 0.6f, 0, 1, 0) == 1) {
        D_00171DC4[0] = D_L00_00221484;
        func_L00_007697C0(0x6D);
        D_00221494 = 7;
    } else {
        func_L00_007697C0(0x6E);
    }
    return 1;
}
