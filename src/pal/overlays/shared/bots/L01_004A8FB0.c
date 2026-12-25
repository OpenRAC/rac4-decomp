#include "common.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 game_frame_count;
extern s32 D_0024AE20[];
extern s16 D_0024AE4C[];
extern u8 *func_0047DE20(void);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern s32 random_choice_no_repeat(void *, s32, ...);
extern void func_0045DFC8(s16, s16, s16, void *, f32, f32, f32, f32);

/* Sometimes has the bot whose turn it is say one of two sets of lines, chosen by `flag`, then
   draws which bot speaks next. At most once in 6000 frames. */
void func_L01_004A8FB0(u8 *moby, s32 flag) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *squad = func_0047DE20();
    s16 message;

    if (vars[0x679] != *(s32 *)(squad + 0x30)) {
        return;
    }
    if (vars[0x688] != 0) {
        return;
    }
    if (moby[0x20] == 0x18 || moby[0x69] == 5) {
        return;
    }
    if (game_frame_count - *(s32 *)(squad + 0x40) < 6000) {
        return;
    }
    if (D_0024AE20[0] == 1 || D_0024AE4C[0] > 0) {
        return;
    }
    if (func_00472E40(8) != 0) {
        return;
    }
    message = -1;
    if (vars[0x679] == 1 && flag != 0) {
        message = random_choice_no_repeat(vars + 0x693, 2, 0x2A58, 0x2A59);
    } else if (vars[0x679] == 2 && flag != 0) {
        message = 0x2A5A;
    } else if (vars[0x679] == 1 && flag == 0) {
        message = random_choice_no_repeat(vars + 0x693, 2, 0x2A5B, 0x2A5C);
    } else if (vars[0x679] == 2 && flag == 0) {
        message = random_choice_no_repeat(vars + 0x693, 2, 0x2A5D, 0x2A5E);
    }
    if (message < 0) {
        return;
    }
    *(s32 *)(squad + 0x18) = game_frame_count;
    *(s32 *)(squad + 0x40) = game_frame_count;
    *(s32 *)(vars + 0x6D4) = message;
    *(s32 *)(squad + 0x30) = func_00472E70(1, 2);
    func_0045DFC8(message, -1, 3, moby, 1.0f, 1.0f, 0.0f, 64.0f);
}
