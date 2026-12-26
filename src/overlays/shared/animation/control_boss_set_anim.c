/* cflags:  */
#include "names/levels.h"
typedef struct { char pad[0x108]; void *child; } Inner;
typedef struct { char pad0[0x54]; unsigned char state; char pad1[0x14]; unsigned char kind; char pad2[0x42]; Inner *inner; } Actor;
extern void func_00560D08(Actor *, int, int, float);
/* Select an animation for the actor or its child. */
void control_boss_set_anim(Actor *moby, int anim, int blend_frames, int flags)
{
    Inner *vars = moby->inner;
    if (moby->kind == 3) {
        switch (anim) { case 0: anim = 13; break; case 1: anim = 16; break; default: break; }
        if (moby->state != 11) func_00560D08(moby, 11, 0, 0.0f);
        func_00560D08(vars->child, anim - 13, flags, (float)blend_frames);
    } else if (moby->state != anim) {
        func_00560D08(moby, anim, flags, (float)blend_frames);
    }
}
