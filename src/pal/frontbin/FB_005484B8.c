#define PAL_SCORE_LOOKUP_FN func_FB_00547A08
#define PAL_SCORE_PLAYER_FN func_FB_00513120
#include "pal/score_display.h"

extern Score D_FB_003543B0;
extern Pl *D_FB_00336538[];
extern u8 D_FB_003549FC[];
extern void func_FB_004974F8(s32);
extern void func_FB_004974D8(s32, s32);

#define PAL_SCORE_STATE D_FB_003543B0
#define PAL_SCORE_PLAYERS D_FB_00336538
#define PAL_SCORE_OUTPUT D_FB_003549FC
#define PAL_SCORE_TIME_FN func_FB_004974F8
#define PAL_SCORE_VALUE_FN func_FB_004974D8

void func_FB_005484B8(void)
{
#include "pal/score_display_body.inc"
}
