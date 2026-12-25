#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x16];
    s16 unk16;
} Type1;

typedef struct {
    u8 pad0[0x14];
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    u8 pad24[0xC];
    u32 unk30;
    u8 pad34[0xC];
    f32 unk40;
    f32 unk44;
    u8 pad48[4];
    Type1 *unk4C;
} Type0;

extern u8 D_00171DEB[];
extern s32 *hero_count_ptr;
extern f32 ui_text_scale_x;
extern f32 ui_text_scale_y;
extern f32 D_00220ACC;
extern f32 D_00220AD0;
extern f32 ui_screen_width;
extern f32 ui_screen_height;

f32 func_00453BA0(s32, f32);
void func_004EE248(Type1 *, s32, s32, f32, f32, f32, u32, f32);

/* Draws the current frame of a sprite widget inside rect, faded by alpha; nothing is drawn
   without a sprite or past its last frame. */
void ui_sprite_widget_draw(Type0 *widget, f32 *rect, f32 alpha) {
    f32 scale;
    f32 x;
    f32 y;
    Type1 *sprite;
    u32 color;
    f32 frame;
    s32 frame_index;
    f32 sx;
    f32 sy;
    f32 t;
    f32 frac;

    if (widget->unk4C == NULL) {
        return;
    }
    scale = widget->unk14;
    if (D_00171DEB[0] != 0 && scale == 6.5f && *hero_count_ptr == 2) {
        scale = 10.136f;
    }
    x = (rect[2] - rect[0]) * scale + rect[0];
    y = (rect[3] - rect[1]) * widget->unk18 + rect[1];
    color = widget->unk30;
    if (alpha < 0.999f) {
        color = (color & 0xFFFFFF) | ((s32)((f32)(color >> 24) * alpha) << 24);
    }
    sprite = widget->unk4C;
    sx = widget->unk1C;
    sy = widget->unk20;
    t = widget->unk40;
    frame = widget->unk44;
    if (sprite != NULL) {
        frame_index = (s32)frame;
        frac = frame - (f32)frame_index;
        if (frame_index < sprite->unk16) {
            if (frac >= 0.001f && frame_index + 1 >= sprite->unk16) {
                return;
            }
            func_004EE248(sprite, (s32)((x + D_00220ACC) * ui_screen_width), (s32)((y + D_00220AD0) * ui_screen_height),
                          sx * ui_text_scale_x, sy * ui_text_scale_y,
                          func_00453BA0(sprite->unk16, t), color, frame);
        }
    }
}
