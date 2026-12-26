#include "common.h"
#include "names/game.h"

extern void moby_start_anim_blend(void *, void *, s32, f32, s32);
extern void moby_set_anim_frame(u8 *arg0, s32 arg1, f32 fparg0);
extern void moby_play_anim_sounds(u8 *, s32, u16);

/* Switches a moby to sequence arg1 with blending over blend_frames frames. Flag 8 skips the animation
   sounds; flag 0x10 sets bit 4 of the halfword at +0x36 during a blend. */
void moby_set_anim_flags(u8 *moby, s32 sequence, s32 blend_frames, s32 flags, f32 frame) {
    if (frame > 0.0f && frame <= 10.0f && !(flags & 8)) {
        moby_play_anim_sounds(moby, sequence, (s32)frame - 1);
    }
    if (blend_frames <= 0) {
        moby_set_anim_frame(moby, sequence, frame);
        return;
    }
    moby_start_anim_blend(moby, *(void **)(*(u32 *)(moby + 0x24) + (sequence << 2) + 0x48), sequence, frame, blend_frames);
    moby[0x55] = moby[0x55] & 0xFD;
    if (flags & 0x10) {
        *(u16 *)(moby + 0x36) = *(u16 *)(moby + 0x36) | 4;
    } else {
        *(u16 *)(moby + 0x36) = *(u16 *)(moby + 0x36) & 0xFFFB;
    }
}
