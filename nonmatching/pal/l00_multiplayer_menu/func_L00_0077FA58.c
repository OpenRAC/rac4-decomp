/* PAL SCES_532.85 near miss.
 * SIZE 192/196 in the original shared translation unit. A nop before div.s and its associated branch displacement differ.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0077FA58 nonmatching/pal/l00_multiplayer_menu/func_L00_0077FA58.c --diff
 */
#include "common.h"
#include "pal/profile_001721E0.h"

typedef struct {
    Type4 prefix;
    u8 pad[0x15F0 - sizeof(Type4)];
    s16 thresholds[10];
} ProfileThresholdView;

extern s32 func_L00_00780C80(f32 value);
extern f32 func_L00_0077FA18(s32 index);
extern s8 D_L00_002219F8[];
extern s32 func_0011D920(s8 *, s8 *, ...);

void func_L00_0077FA58(s32 score, s8 *result)
{
    f32 value = (f32)score;
    s32 index = func_L00_00780C80(value);
    f32 lower = func_L00_0077FA18(index);
    const ProfileThresholdView *profile = (const ProfileThresholdView *)&D_001721E0;
    f32 upper = (f32)profile->thresholds[index - 1];
    f32 width = upper - lower;
    f32 fraction;

    if (index < 10) {
        fraction = (value - lower) / width;
    } else {
        fraction = 0.0f;
    }
    func_0011D920(result, D_L00_002219F8, index, (s32)(fraction * 100.0f));
}
