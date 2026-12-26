#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    char pad0[0x16];
    s16 limit;
} Emitter;

typedef struct {
    char pad0[0x14];
    f32 scaleX;
    f32 scaleY;
    f32 f1C;
    f32 f20;
    char pad24[0xC];
    u32 color;
    char pad34[0xC];
    f32 f40;
    f32 f44;
    char pad48[4];
    Emitter *emitter;
} Object;

extern u8 widescreen_enabled[];
extern s32 *hero_count_ptr;
extern f32 ui_text_scale_x;
extern f32 ui_text_scale_y;
extern f32 gui_screen_offset_x;
extern f32 gui_screen_offset_y;
extern f32 ui_screen_width;
extern f32 ui_screen_height;

extern f32 angle_wrap_floor(f32);
extern void sprite_anim_apply_frame(void *, s32, s32, f32, f32, f32, u32, f32);

static inline void draw(Emitter *emitter, f32 x, f32 y, u32 color,
                        f32 first, f32 second, f32 parameter, f32 time)
{
    s32 frame, limit, ix, iy;
    f32 fraction, third;
    if (emitter == 0)
        return;
    frame = (s32)time;
    limit = emitter->limit;
    fraction = time - (f32)frame;
    if (frame >= limit)
        return;
    if (fraction >= 0.001f && frame + 1 >= limit)
        return;
    x = (x + gui_screen_offset_x) * ui_screen_width;
    y = (y + gui_screen_offset_y) * ui_screen_height;
    first *= ui_text_scale_x;
    second *= ui_text_scale_y;
    ix = (s32)x;
    iy = (s32)y;
    third = angle_wrap_floor(parameter);
    sprite_anim_apply_frame(emitter, ix, iy, first, second, third, color, time);
}
/* Draws the current frame of a sprite widget inside rect, faded by alpha; nothing is drawn
   without a sprite or past its last frame. */
void ui_sprite_widget_draw(Object *obj, const f32 *rect, f32 alpha)
{
    f32 scale, x0, y0, x, y;
    u32 color;
    if (obj->emitter == 0)
        return;
    scale = obj->scaleX;
    if (widescreen_enabled[0] && scale == 6.5f && *hero_count_ptr == 2)
        scale = 10.136f;
    x = (rect[2] - rect[0]) * scale + rect[0];
    y = (rect[3] - rect[1]) * obj->scaleY + rect[1];
    color = obj->color;
    if (alpha < 0.999f)
        color = (color & 0xFFFFFF) | ((u32)(s32)((f32)(color >> 24) * alpha) << 24);
    draw(obj->emitter, x, y, color, obj->f1C, obj->f20, obj->f40, obj->f44);
}
