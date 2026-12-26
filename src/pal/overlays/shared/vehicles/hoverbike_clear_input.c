#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

typedef struct Obj {
    u8 pad0[0x1C8];
    u8 f1C8[0x28];
    f32 f1F0;
    f32 f1F4;
} Obj;

extern void math_velocity_approach_accel(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
extern f32 hoverbike_work[];

s32 hoverbike_clear_input(void *arg0, Obj *arg1)
{
    math_velocity_approach_accel(arg1->f1C8, 0.0f, 0.0020943952f, 0.0020943952f, 0.17453294f);
    hoverbike_work[12] = 0.0f;
    hoverbike_work[13] = 0.0f;
    hoverbike_work[14] = 0.0f;
    hoverbike_work[15] = 0.0f;
    hoverbike_work[16] = 0.0f;
    hoverbike_work[17] = 0.0f;
    arg1->f1F0 = 0.0f;
    arg1->f1F4 = 0.0f;
    return 0;
}
