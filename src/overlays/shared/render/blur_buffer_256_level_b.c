#include "common.h"
#include "names/levels.h"

extern void func_0068A020(s32, s32, s32, s32, s32);

/* Blurs a 256 by 256 buffer through a second, temporary buffer: passes the two sizes on to
   func_0068A020. */
void blur_buffer_256_level_b(s32 packet, s32 buffer, s32 temp_buffer) {
    func_0068A020(packet, buffer, 0x100, 0x100, temp_buffer);
}
