#include "common.h"
#include "names/game.h"

extern void moby_start_anim_blend(void *, void *, s32, f32, s32);
extern void moby_set_anim_frame(u8 *arg0, s32 arg1, f32 fparg0);
extern void moby_play_anim_sounds(u8 *, s32, u16);

/* Switches a moby to sequence arg1 at a frame, playing the sounds up to it, and blends over blend_frames
   frames when above 0. */
void moby_set_anim(u8 *moby, s32 sequence, s32 blend_frames, f32 frame) {
    u8 temp_v0;
    temp_v0 = (*(u8 **)(*(u32 *)(moby + 0x24) + (sequence << 2) + 0x48))[0x10];
    if ((f32) temp_v0 <= frame) {
        frame = (f32) (temp_v0 - 1);
    }
    if (frame > 0.0f && frame <= 11.0f) {
        moby_play_anim_sounds(moby, sequence, (s32)frame);
    }
    if (blend_frames <= 0) {
        moby_set_anim_frame(moby, sequence, frame);
        return;
    }
    moby_start_anim_blend(moby, *(void **)(*(u32 *)(moby + 0x24) + (sequence << 2) + 0x48), sequence, frame, blend_frames);
    moby[0x55] = moby[0x55] & 0xFD;
}
