#include "common.h"
#include "names/game.h"

extern void gif_blur_buffer(s32, s32, s32, s32, s32);

/* Blurs a 256x256 buffer, using a second buffer as work space. */
void blur_buffer_256(s32 cursor, s32 source, s32 work) {
    gif_blur_buffer(cursor, source, 0x100, 0x100, work);
}
