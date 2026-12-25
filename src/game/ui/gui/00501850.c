#include "common.h"
#include "names/game_data.h"
#include "names/resident_data.h"
f32 D_00222040 = 0;
s32 D_00222044 = 0;
u8 D_00220AC0 = 0;
extern f32 view_render_params[];
extern s32 font_current, game_state;
extern u8 D_0021EE18;
extern void func_00447BA8(void);
extern void func_004E7990(s32, u64, s32);
/* Saves a render parameter and sets it to 0.62, refreshes the view, sets GS register 0x47 and
   remembers the current font; D_00220AC0 is set when the game state or D_0021EE18 is nonzero. */
void func_00501850(void) {
    D_00222040 = view_render_params[44];
    view_render_params[44] = 0.62f;
    func_00447BA8();
    func_004E7990(0x47, 0x33001, 0);
    D_00222044 = font_current;
    if (game_state != 0) {
        D_00220AC0 = 1;
    } else if (D_0021EE18 != 0) {
        D_00220AC0 = 1;
    } else {
        D_00220AC0 = 0;
    }
}
