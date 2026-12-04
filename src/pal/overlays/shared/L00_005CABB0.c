#include "common.h"
#include "pal/record_001F1480.h"

u32 D_0021DAF0 = 0;
extern s32 func_0045DFC8(s16, s16, s16, s32, f32, f32, f32, f32);

s32 func_L00_005CABB0(s16 arg0, s16 arg1, u32 arg2, s32 arg3)
{
    if (D_001F1480[arg1].f4 == 0 || arg2 < D_0021DAF0 - D_001F1480[arg1].f4) {
        if (D_001F1480[arg1].f4 < D_0021DAF0)
            D_001F1480[arg1].f4 = D_0021DAF0;
        return func_0045DFC8(arg0, arg1, arg3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
    }
    return 0;
}
