/* cflags: -Wuninitialized */
#include "common.h"
#include "names/pal/level_01.h"
extern void func_0044E528(u64, s64, s64, u64);
extern s32 quad_corners;
/* Sets the GS test register (0x47) of the draw buffer to 0x513F1. */
void func_L01_0055F7C8(void)
{
    func_0044E528((u64)&quad_corners, 0x47, 0x513F1, 0U);
}
