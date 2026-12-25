#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern void vif_draw_texture_to_target(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                          s32, s32, s32);

/* Draws a whole texture scaled onto a whole target, taking every size as at least 64 and working
   out the texture's log2 sizes. */
void vif_scale_texture_to_target(s32 cursor, s32 packet_count, s32 texture, s32 width, s32 height, s32 target, s32 target_width, s32 target_height)
{
    s32 log_width;
    s32 log_height;

    if (width < 64) {
        width = 64;
    }
    if (height < 64) {
        height = 64;
    }
    if (target_width < 64) {
        target_width = 64;
    }
    if (target_height < 64) {
        target_height = 64;
    }

    if (width & (width - 1)) {
        log_width = 31 - plzcw_asm(width);
    } else {
        log_width = 30 - plzcw_asm(width);
    }
    if (height & (height - 1)) {
        log_height = 31 - plzcw_asm(height);
    } else {
        log_height = 30 - plzcw_asm(height);
    }
    vif_draw_texture_to_target(cursor, packet_count, texture, width, height, width >> 6, log_width, log_height, target, target_width, target_height, target_width >> 6, 0x98,
                  0x98, target_width * 16 + 0x98, target_height * 16 + 0x98, 0, 0, width * 16, height * 16);
}
