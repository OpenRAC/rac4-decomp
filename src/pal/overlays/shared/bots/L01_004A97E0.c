#include "common.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 game_frame_count;
extern s32 current_level;
extern s32 D_0024AE20[];
extern s16 D_0024AE4C[];
extern u8 *func_0047DE20(void);
extern s32 func_00472E40(s32);
extern s32 random_choice_no_repeat(void *, s32, ...);
extern void func_0045DFC8(s16, s16, s16, void *, f32, f32, f32, f32);

/* Sometimes has the bot say a line that depends on whether `health` is under a tenth of its
   maximum. At most once in 6000 frames, with a one in eight chance; level 13 has a line of its
   own. */
void func_L01_004A97E0(u8 *moby, f32 health) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *state = func_0047DE20();
    s16 id;

    if (vars[0x688] != 0) {
        return;
    }
    if (moby[0x20] == 0x18 || moby[0x69] == 5) {
        return;
    }
    if (game_frame_count - *(s32 *)(state + 0x50) < 6000) {
        return;
    }
    if (D_0024AE20[0] == 1 || D_0024AE4C[0] > 0) {
        return;
    }
    if (func_00472E40(8) != 0) {
        return;
    }
    id = -1;
    if (current_level == 13 && vars[0x679] == 1 && (vars[0x674] == 8 || moby[0x20] == 0x12)) {
        id = 0x2896;
    } else if (vars[0x679] == 1) {
        if (health < (f32)*(s32 *)(vars + 0x54) * 0.1f) {
            id = random_choice_no_repeat(vars + 0x697, 5, 0x2A6E, 0x2A6F, 0x2A70, 0x2A72, 0x2AB8);
        } else {
            id = random_choice_no_repeat(vars + 0x697, 4, 0x2A76, 0x2A77, 0x2A81, 0x2A73);
        }
    } else if (vars[0x679] == 2) {
        if (health < (f32)*(s32 *)(vars + 0x54) * 0.1f) {
            id = random_choice_no_repeat(vars + 0x697, 5, 0x2A71, 0x2A74, 0x2ABD, 0x2ABF, 0x2ABE);
        } else {
            id = random_choice_no_repeat(vars + 0x697, 6, 0x2A7C, 0x2A7D, 0x2A7E, 0x2A7F, 0x2A80, 0x2A78);
        }
    }
    if (id >= 0) {
        *(s32 *)(state + 0x18) = game_frame_count;
        *(s32 *)(vars + 0x6D4) = id;
        *(s32 *)(state + 0x50) = game_frame_count;
        func_0045DFC8(id, -1, 3, moby, 1.0f, 1.0f, 0.0f, 64.0f);
    }
}
