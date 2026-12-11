#include "pal/score_display.h"

extern Score D_L10_0038B780;
extern Pl *D_L10_00362DB8[];
extern u8 D_L10_0038BDCC[];
extern void func_L00_00626408(s32);
extern void func_L00_006263E8(s32, s32);

#define PAL_SCORE_STATE D_L10_0038B780
#define PAL_SCORE_PLAYERS D_L10_00362DB8
#define PAL_SCORE_OUTPUT D_L10_0038BDCC
#define PAL_SCORE_TIME_FN func_L00_00626408
#define PAL_SCORE_VALUE_FN func_L00_006263E8

void func_L10_0067FCD0(void)
{
#include "pal/score_display_body.inc"
}
