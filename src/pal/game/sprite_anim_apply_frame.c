#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 *data;
    u8 pad4[0xC];
    s16 count;
    u8 pad12[2];
    u8 f14;
} Emitter;

typedef struct {
    u8 pad0[0x10];
    s32 x;
    s32 y;
} Bounds;

extern Bounds screen_info;

extern void sprite_anim_offset_points(void *, s32, s32, s32);
extern void sprite_anim_scale_points(void *, s16, s32, s32, f32, f32);
extern void sprite_anim_blend_points(void *, s32, s32, s32, f32, f32, f32);
extern void sprite_anim_add_shape(Emitter *, u32, s32);

void sprite_anim_apply_frame(Emitter *e, s32 ix, s32 iy, f32 first, f32 second, f32 third, u32 color, f32 time)
{
    s32 frame;
    s32 n;
    u8 *p;
    f32 frac;

    if ((color >> 24) == 0) return;
    second *= 1.0769231f;
    frame = (s32)time;
    n = e->count;
    frac = time - (f32)frame;
    ix = (ix << 4) + screen_info.x;
    iy = (iy << 4) + screen_info.y;
    p = e->data + frame * (n << 2);
    if (frac < 0.001f) {
        if (first == 1.0f && second == 1.0f) {
            sprite_anim_offset_points(p, n, ix, iy);
        } else {
            sprite_anim_scale_points(p, e->count, ix, iy, first, second);
        }
    } else {
        sprite_anim_blend_points(p, n, ix, iy, first, second, frac);
    }
    sprite_anim_add_shape(e, color, e->f14);
}
