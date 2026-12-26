/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
#include "common.h"

#include "vu0.h"
#include "names/levels.h"
// Clear the object's state words and quadword vectors.
void hero_reset_motion_vectors(u8 *p) {
    *(s32 *)(p + 0x1B0) = 0;
    *(s32 *)(p + 0x1780) = 0;
    *(s32 *)(p + 0x1784) = 0;
    qzero(p + 0x140);
    qzero(p + 0x130);
    qzero(p + 0x150);
    qzero(p + 0x160);
    qzero(p + 0x170);
    qzero(p + 0x1A0);
    qzero(p + 0xC0);
    *(s32 *)(p + 0x17A4) = 0;
    *(s32 *)(p + 0x1B8) = 0;
}
