#include "common.h"
#include "names/levels.h"

extern s32 D_00222C08;
extern s32 D_00327998[];
extern void func_006215E8(s32);
extern void func_006229E0(s32);
extern void func_00623DB8(s32, s32, s32, s32);
extern void skin_menu_release_ui_level(void);

// Tear down the single entry: run func_00623DB8 with the key D_00222C08 and
// `skin_menu_release_ui_level`, release (func_006215E8) and clear the handles at +0x138C,
// +0x1390, +0x1394 and +0x139C of D_00327998, then run func_006229E0.
void skin_menu_teardown_level(void) {
    func_00623DB8(0, 0, D_00222C08, 0);
    skin_menu_release_ui_level();
    if (D_00327998[0x138C / 4] != 0) {
        func_006215E8(D_00327998[0x138C / 4]);
        D_00327998[0x138C / 4] = 0;
    }
    if (D_00327998[0x1390 / 4] != 0) {
        func_006215E8(D_00327998[0x1390 / 4]);
        D_00327998[0x1390 / 4] = 0;
    }
    if (D_00327998[0x1394 / 4] != 0) {
        func_006215E8(D_00327998[0x1394 / 4]);
        D_00327998[0x1394 / 4] = 0;
    }
    if (D_00327998[0x139C / 4] != 0) {
        func_006215E8(D_00327998[0x139C / 4]);
        D_00327998[0x139C / 4] = 0;
    }
    func_006229E0(0);
}
