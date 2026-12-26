/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u128 *f10;
    u128 *f14;
} Struct1D3F40;

typedef struct {
    u8 *frame_data;
    u8 pad4[0xC];
    s16 point_count;
    u8 pad12[0x2];
    u8 f14;
} SpriteAnim;

extern Struct1D3F40 screen_info;

void sprite_anim_offset_points(void *, s32, u128 *, u128 *);
void sprite_anim_scale_points(void *, s32, u128 *, u128 *, f32, f32);
void sprite_anim_blend_points(void *, s32, u128 *, u128 *, f32, f32, f32);
void sprite_anim_add_shape(SpriteAnim *, u32, u8);

/* Applies one frame of animated 4-byte data to two qword arrays at the given offsets: a plain
   copy, a scaled copy, or a blend with the next frame. Does nothing when the top byte of the
   third argument is 0. */
void sprite_anim_apply_frame(SpriteAnim *anim, u32 arg1, u32 arg2, u32 arg3, f32 scale_a, f32 scale_b, f32 arg6, f32 time) {
    if ((arg3 >> 24) != 0) {
        s32 frame = (s32)time;
        s32 count = anim->point_count;
        f32 fraction = time - (f32)frame;
        void *frame_data;

        arg1 = (arg1 << 4) + (u32)screen_info.f10;
        arg2 = (arg2 << 4) + (u32)screen_info.f14;
        frame_data = anim->frame_data + frame * (count << 2);

        if (fraction < 0.001f) {
            if (scale_a == 1.0f && scale_b == 1.0f) {
                sprite_anim_offset_points(frame_data, count, (u128 *)arg1, (u128 *)arg2);
            } else {
                sprite_anim_scale_points(frame_data, anim->point_count, (u128 *)arg1, (u128 *)arg2, scale_a, scale_b);
            }
        } else {
            sprite_anim_blend_points(frame_data, count, (u128 *)arg1, (u128 *)arg2, scale_a, scale_b, fraction);
        }
        sprite_anim_add_shape(anim, arg3, anim->f14);
    }
}
