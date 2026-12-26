#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 unknown0[0x10];
    u8 frameCount;
    u8 unknown11[0xF];
    u8 data[0];
} Animation;
typedef struct {
    u8 unknown0[0x48];
    Animation *animations[0];
} Resource;
typedef struct {
    u8 unknown0[0x24];
    Resource *resource;
    u8 unknown28[0x2D];
    u8 flags55;
} Object;
extern void moby_play_anim_sounds(Object *, s32, u16);
extern void moby_set_anim_frame_pal(Object *, s32, f32);
extern void moby_start_anim_blend(Object *, Animation *, s32, f32, s32);

/* Switches a moby to sequence arg1 at a frame, playing the sounds up to it, and blends over arg2
   frames when above 0. */
void moby_set_anim(Object *object, s32 index, s32 mode, f32 frame)
{
    Animation *animation = ((Resource *)((u32)object->resource + ((u32)index << 2)))->animations[0];
    s32 count = animation->frameCount;
    if ((f32)count <= frame)
        frame = (f32)(count - 1);
    if (frame > 0.0f && frame <= 11.0f)
        moby_play_anim_sounds(object, index, (u16)(s32)frame);
    if (mode <= 0) {
        moby_set_anim_frame_pal(object, index, frame);
    } else {
        animation = ((Resource *)((u32)object->resource + ((u32)index << 2)))->animations[0];
        moby_start_anim_blend(object, animation, index, frame, mode);
        object->flags55 &= 0xFD;
    }
}
