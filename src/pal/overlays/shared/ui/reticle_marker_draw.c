#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 angle_add_pal(f32, f32);
typedef struct {
    u8 p0[0x10]; f32 scale; s32 color; s32 texture_id; f32 angle; u8 p20[6]; s16 copy_count; f32 angle_step; s32 mode;
    u8 p30[8]; f32 width; f32 height;
} S_59FE30;
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern void screen_picture_draw_rotated(f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
extern s32 texture_cache_get_tex0(s32, s32);

/* PAL: from rac3-decomp's func_00385778 */
void reticle_marker_draw(S_59FE30 *marker, f32 x, f32 y) {
    s32 texture;
    f32 width, height, angle;
    f32 down_offset[4], right_offset[4];
    s32 i;
    if (marker == 0) return;
    width = marker->width;
    height = marker->height;
    texture = texture_cache_get_tex0(marker->texture_id, 1);
    angle = marker->angle;
    switch (marker->mode) {
    case 0:
        for (i = 0; i < marker->copy_count; i++) {
            screen_picture_draw_rotated(x, y, width * marker->scale, height * marker->scale, angle, 0x3F, 0x3F, texture, 0xFFFFF3, marker->color, 0, 0, 0.0f, 0.0f);
            angle = angle_add_pal(angle, marker->angle_step);
        }
        break;
    case 1:
        down_offset[0] = height * math_sin(angle) * marker->scale;
        down_offset[1] = height * math_cos(angle) * marker->scale;
        right_offset[0] = width * math_cos(angle) * marker->scale;
        right_offset[1] = -width * math_sin(angle) * marker->scale;
        screen_picture_draw_rotated(x, y, width * marker->scale, height * marker->scale, angle, 0x3F, 0x3F, texture, 0xFFFFF3, marker->color, 0, 0, 0.0f, 0.0f);
        screen_picture_draw_rotated(x + right_offset[0], y + right_offset[1], width * marker->scale, height * marker->scale, angle, 0x3F, 0x3F, texture, 0xFFFFF3, marker->color, 1, 0, 0.0f, 0.0f);
        screen_picture_draw_rotated(x - down_offset[0], y - down_offset[1], width * marker->scale, height * marker->scale, angle, 0x3F, 0x3F, texture, 0xFFFFF3, marker->color, 0, 1, 0.0f, 0.0f);
        screen_picture_draw_rotated(x + right_offset[0] - down_offset[0], y + right_offset[1] - down_offset[1], width * marker->scale, height * marker->scale, angle, 0x3F, 0x3F, texture, 0xFFFFF3, marker->color, 1, 1, 0.0f, 0.0f);
        break;
    case 2:
        screen_picture_draw_rotated(x, y, width * marker->scale, height * marker->scale, angle, 0x3F, 0x3F, texture, 0xFFFFF3, marker->color, 0, 0, 0.5f, 0.5f);
        break;
    }
}
