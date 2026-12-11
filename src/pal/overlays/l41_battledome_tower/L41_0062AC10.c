#include "pal/score_display.h"

extern Score D_L41_0036D600;
extern Pl *D_L41_00344C38[];
extern u8 D_L41_0036DC4C[];
extern void func_L00_00621950(s32);
extern void func_L00_00621910(s32, s32);

#define PAL_SCORE_STATE D_L41_0036D600
#define PAL_SCORE_PLAYERS D_L41_00344C38
#define PAL_SCORE_OUTPUT D_L41_0036DC4C
#define PAL_SCORE_TIME_FN func_L00_00621950
#define PAL_SCORE_VALUE_FN func_L00_00621910

void func_L41_0062AC10(void)
{
#include "pal/score_display_body.inc"
}
