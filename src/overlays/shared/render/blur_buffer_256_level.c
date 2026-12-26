#include "common.h"
#include "names/levels.h"

extern void func_00689868(s32, s32, s32, s32, s32);

/* Blurs a 256 by 256 buffer through a second, temporary buffer: passes the two sizes on to
   func_00689868. */
void blur_buffer_256_level(s32 packet, s32 buffer, s32 temp_buffer) {
    func_00689868(packet, buffer, 0x100, 0x100, temp_buffer);
}
