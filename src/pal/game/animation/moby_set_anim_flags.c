#include "common.h"
#include "names/pal/game.h"

extern void func_0047C880(void *, s32, s32);
extern void func_004740D0(void *, s32, f32);
extern void moby_start_anim_blend(void *, void *, s32, f32, s32);

/* Switches a moby to sequence `sequence` with blending over blend_frames frames. Flag 8 skips the animation
   sounds; flag 0x10 sets bit 4 of the halfword at +0x36 during a blend. */
void func_00474260(u8 *moby, s32 sequence, s32 blend_frames, s32 flags, f32 value)
{
    u8 *entry;
    if (value > 0.0f && value <= 10.0f && (flags & 8) == 0) {
        func_0047C880(moby, sequence, ((s32)value - 1) & 0xFFFF);
    }
    if (blend_frames <= 0) {
        func_004740D0(moby, sequence, value);
        return;
    }
    entry = *(u8 **)(*(u32 *)(moby + 0x24) + (sequence << 2) + 0x48);
    moby_start_anim_blend(moby, entry, sequence, value, blend_frames);
    moby[0x55] &= 0xFD;
    if ((flags & 0x10) != 0) {
        *(u16 *)(moby + 0x36) |= 4;
    } else {
        *(u16 *)(moby + 0x36) &= 0xFFFB;
    }
}
