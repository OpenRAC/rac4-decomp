#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 func_00454328(f32, f32);
typedef struct {
    u8 p0[0x10]; f32 f10; s32 f14; s32 f18; f32 f1C; u8 p20[6]; s16 h26; f32 f28; s32 f2C;
    u8 p30[8]; f32 f38; f32 f3C;
} S_59FE30;
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern void screen_picture_draw_rotated(f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
extern s32 func_004495D8(s32, s32);

/* PAL: from rac3-decomp's func_00385778 */
void reticle_marker_draw(S_59FE30 *marker, f32 x, f32 y) {
    s32 texture;
    f32 width, height, angle;
    f32 down_offset[4], right_offset[4];
    s32 i;
    if (marker == 0) return;
    width = marker->f38;
    height = marker->f3C;
    texture = func_004495D8(marker->f18, 1);
    angle = marker->f1C;
    switch (marker->f2C) {
    case 0:
        for (i = 0; i < marker->h26; i++) {
            screen_picture_draw_rotated(x, y, width * marker->f10, height * marker->f10, angle, 0x3F, 0x3F, texture, 0xFFFFF3, marker->f14, 0, 0, 0.0f, 0.0f);
            angle = func_00454328(angle, marker->f28);
        }
        break;
    case 1:
        down_offset[0] = height * math_sin(angle) * marker->f10;
        down_offset[1] = height * math_cos(angle) * marker->f10;
        right_offset[0] = width * math_cos(angle) * marker->f10;
        right_offset[1] = -width * math_sin(angle) * marker->f10;
        screen_picture_draw_rotated(x, y, width * marker->f10, height * marker->f10, angle, 0x3F, 0x3F, texture, 0xFFFFF3, marker->f14, 0, 0, 0.0f, 0.0f);
        screen_picture_draw_rotated(x + right_offset[0], y + right_offset[1], width * marker->f10, height * marker->f10, angle, 0x3F, 0x3F, texture, 0xFFFFF3, marker->f14, 1, 0, 0.0f, 0.0f);
        screen_picture_draw_rotated(x - down_offset[0], y - down_offset[1], width * marker->f10, height * marker->f10, angle, 0x3F, 0x3F, texture, 0xFFFFF3, marker->f14, 0, 1, 0.0f, 0.0f);
        screen_picture_draw_rotated(x + right_offset[0] - down_offset[0], y + right_offset[1] - down_offset[1], width * marker->f10, height * marker->f10, angle, 0x3F, 0x3F, texture, 0xFFFFF3, marker->f14, 1, 1, 0.0f, 0.0f);
        break;
    case 2:
        screen_picture_draw_rotated(x, y, width * marker->f10, height * marker->f10, angle, 0x3F, 0x3F, texture, 0xFFFFF3, marker->f14, 0, 0, 0.5f, 0.5f);
        break;
    }
}
