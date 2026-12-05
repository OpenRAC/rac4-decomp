#include "common.h"
#include "vu0.h"

extern void func_004F6D08(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                          s32, s32, s32);

void func_004F6EF8(s32 a0, s32 a1, s32 a2, s32 width, s32 height, s32 a5, s32 width2, s32 height2)
{
    s32 log_w;
    s32 log_h;

    if (width < 64) {
        width = 64;
    }
    if (height < 64) {
        height = 64;
    }
    if (width2 < 64) {
        width2 = 64;
    }
    if (height2 < 64) {
        height2 = 64;
    }

    if (width & (width - 1)) {
        log_w = 31 - plzcw_asm(width);
    } else {
        log_w = 30 - plzcw_asm(width);
    }
    if (height & (height - 1)) {
        log_h = 31 - plzcw_asm(height);
    } else {
        log_h = 30 - plzcw_asm(height);
    }
    func_004F6D08(a0, a1, a2, width, height, width >> 6, log_w, log_h, a5, width2, height2, width2 >> 6, 0x98,
                  0x98, width2 * 16 + 0x98, height2 * 16 + 0x98, 0, 0, width * 16, height * 16);
}
