#include "common.h"
#include "names/game.h"

extern void moby_start_anim_blend(void *, void *, s32, f32, s32);

/* Switches a moby to sequence `sequence` at frame `frame`, limited to the last frame, without blending. */
void moby_set_anim_frame(u8 *moby, s32 sequence, f32 frame) {
    u8 *temp_a1;
    u8 temp_v0;
    f32 var_f12;
    var_f12 = frame;
    temp_a1 = *(u8 **)(*(u32 *)(moby + 0x24) + (sequence << 2) + 0x48);
    temp_v0 = temp_a1[0x10];
    if ((f32) temp_v0 <= var_f12) {
        var_f12 = (f32) (temp_v0 - 1);
    }
    moby_start_anim_blend(moby, temp_a1, sequence, var_f12, 0);
    moby[0x55] = moby[0x55] & 0xFD;
}
