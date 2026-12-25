#include "common.h"
#include "names/pal/resident_data.h"

extern s32 D_001DFD78[];
extern s32 screen_info[];
extern void func_00138FF0(void *buf, s16 a, s16 b, s32 c, s16 x0, s16 y0, s16 x1, s16 y1);
extern s32 func_00126E20(s32);
extern void func_001392B0(void *buf, s32 arg);

void func_L00_005C66E8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4) {
    u8 buf[0x70];

    func_00138FF0(buf, D_001DFD78[0] >> 8, screen_info[0] >> 6, 0x30, arg0, arg1, arg2, arg3);
    func_00126E20(0);
    func_001392B0(buf, arg4);
}
