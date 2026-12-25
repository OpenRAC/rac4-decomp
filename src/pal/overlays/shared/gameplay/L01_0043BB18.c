#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 func_0046C940(u8 *);
extern void func_L01_005AB390(u8 *arg0, vu0_q arg1);
extern s32 func_00480F40(void *arg0);
extern s32 anim_passed_frame_mp(u8 *moby, f32 value);
extern int func_L01_00592EB8(float x, float y, float z, void *object, int bone, int mode, int first, int second, int third);
extern s32 moby_stop_action(void *object, s32 mode, s32 temporary);
extern s32 moby_start_action(s32 a, s32 lvl, void (*cb)(s32, s32), s32 fa, s32 fc, s32 fb, f32 f);
extern void func_L01_0043BC68(s32, s32);

// Event 1: calls func_L01_005AB390 with vars+0x50 if func_0046C940 < 9 else func_00480F40, then func_L01_00592EB8
// if `anim_passed_frame_mp`(9) else `moby_stop_action` if func_0046C940 > 22; event 4: `moby_start_action` with func_L01_0043BC68. Returns 1.
s32 func_L01_0043BB18(u8 *moby, s32 arg1) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    switch (arg1) {
    case 1:
        if (func_0046C940(moby) < 9.0f) {
            func_L01_005AB390(moby, *(vu0_q *)(vars + 0x50));
        } else {
            func_00480F40(moby);
        }
        if (anim_passed_frame_mp(moby, 9.0f) != 0) {
            func_L01_00592EB8(0.5f, (f32)vars[0x350], 1.0f, moby, 0,
                              (*(u16 *)(vars + 0x6C) & 0x1000) ? 0x800 : 1, 0, 1, 1);
        } else if (func_0046C940(moby) > 22.0f) {
            moby_stop_action(moby, vars[0x123], 0);
        }
        break;
    case 4:
        moby_start_action((s32)moby, 6, func_L01_0043BC68, 0, 0, 0, 0.0f);
        break;
    }
    return 1;
}
