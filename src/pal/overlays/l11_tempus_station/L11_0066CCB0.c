#include "pal/score_display.h"

extern Score D_L11_0038B500;
extern Pl *D_L11_00362B38[];
extern u8 D_L11_0038BB4C[];
extern void func_L00_00621A00(s32);
extern void func_L00_006219E0(s32, s32);

#define PAL_SCORE_STATE D_L11_0038B500
#define PAL_SCORE_PLAYERS D_L11_00362B38
#define PAL_SCORE_OUTPUT D_L11_0038BB4C
#define PAL_SCORE_TIME_FN func_L00_00621A00
#define PAL_SCORE_VALUE_FN func_L00_006219E0

void func_L11_0066CCB0(void)
{
#include "pal/score_display_body.inc"
}
