#include "pal/score_display.h"

extern Score D_L07_0038B400;
extern Pl *D_L07_00362A38[];
extern u8 D_L07_0038BA4C[];
extern void func_L00_006219C0(s32);
extern void func_L00_006219A0(s32, s32);

#define PAL_SCORE_STATE D_L07_0038B400
#define PAL_SCORE_PLAYERS D_L07_00362A38
#define PAL_SCORE_OUTPUT D_L07_0038BA4C
#define PAL_SCORE_TIME_FN func_L00_006219C0
#define PAL_SCORE_VALUE_FN func_L00_006219A0

void func_L07_0065D3E8(void)
{
#include "pal/score_display_body.inc"
}
