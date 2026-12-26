#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_L00_0069DC90(void);
extern void func_L00_0069DC48(s32 a);
extern s32 func_L01_0065B800(s32 a);
extern void func_0065A068(s32 a, f32 b);
extern s32 game_state;

// Save the current state, then step over 20 slots whose fractional argument lies in (0, 1).
void weapon_pickup_hud_set_alpha(s32 arg0, f32 fparg0) {
    s32 saved;
    s32 i;

    saved = func_L00_0069DC90();
    func_L00_0069DC48(arg0);
    if (func_L01_0065B800(0x1D0000) == 0) {
        func_L00_0069DC48(saved);
        return;
    }
    if (game_state == 0) {
        i = 0;
        do {
            if (!(fparg0 <= 0.0f) && fparg0 < 1.0f) {
                func_0065A068(i + 0x1D0001, fparg0);
            }
            i += 1;
        } while (i < 0x14);
    }
    func_L00_0069DC48(saved);
}
