#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x16];
    s16 frame_count;
} SpriteAnim;

typedef struct {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 scale_x;
    f32 scale_y;
    u8 pad24[0xC];
    u32 color;
    u8 pad34[0xC];
    f32 unk40;
    f32 frame;
    u8 pad48[4];
    SpriteAnim *sprite;
} SpriteWidget;

extern u8 widescreen_enabled[];
extern s32 *hero_count_ptr;
extern f32 ui_text_scale_x;
extern f32 ui_text_scale_y;
extern f32 gui_screen_offset_x;
extern f32 gui_screen_offset_y;
extern f32 ui_screen_width;
extern f32 ui_screen_height;

f32 angle_wrap_floor(s32, f32);
void sprite_anim_apply_frame(SpriteAnim *, s32, s32, f32, f32, f32, u32, f32);

/* Draws the current frame of a sprite widget inside rect, faded by alpha; nothing is drawn
   without a sprite or past its last frame. */
void ui_sprite_widget_draw(SpriteWidget *widget, f32 *rect, f32 alpha) {
    f32 scale;
    f32 x;
    f32 y;
    SpriteAnim *sprite;
    u32 color;
    f32 frame;
    s32 frame_index;
    f32 sx;
    f32 sy;
    f32 t;
    f32 frac;

    if (widget->sprite == NULL) {
        return;
    }
    scale = widget->x;
    if (widescreen_enabled[0] != 0 && scale == 6.5f && *hero_count_ptr == 2) {
        scale = 10.136f;
    }
    x = (rect[2] - rect[0]) * scale + rect[0];
    y = (rect[3] - rect[1]) * widget->y + rect[1];
    color = widget->color;
    if (alpha < 0.999f) {
        color = (color & 0xFFFFFF) | ((s32)((f32)(color >> 24) * alpha) << 24);
    }
    sprite = widget->sprite;
    sx = widget->scale_x;
    sy = widget->scale_y;
    t = widget->unk40;
    frame = widget->frame;
    if (sprite != NULL) {
        frame_index = (s32)frame;
        frac = frame - (f32)frame_index;
        if (frame_index < sprite->frame_count) {
            if (frac >= 0.001f && frame_index + 1 >= sprite->frame_count) {
                return;
            }
            sprite_anim_apply_frame(sprite, (s32)((x + gui_screen_offset_x) * ui_screen_width), (s32)((y + gui_screen_offset_y) * ui_screen_height),
                          sx * ui_text_scale_x, sy * ui_text_scale_y,
                          angle_wrap_floor(sprite->frame_count, t), color, frame);
        }
    }
}
