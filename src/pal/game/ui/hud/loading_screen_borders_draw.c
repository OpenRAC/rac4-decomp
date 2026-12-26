#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

f32 joint_transform_valid = 0.13f;
f32 loading_screen_border_fraction = 0.125f;
f32 D_002210A8 = 60.0f;
f32 loading_screen_border_width = 64.0f;
f32 loading_screen_border_height = 64.0f;
f32 D_002210B4 = 0.0f;
f32 D_002210B8 = 15.0f;
f32 D_002210C0 = 375.0f;
f32 D_002210C4 = 60.0f;
u64 dying_moby_count = 0xFFFFFFFF803C3C3CULL;

extern f32 loading_screen_border_tile_width;
extern s32 screen_info[];
extern const s32 loading_screen_top_border_images[];
extern const s32 loading_screen_bottom_border_images[];

extern void *memcpy(void *, const void *, u32);
extern void gs_add_register_write(s32, u64, s32);
extern u64 texture_cache_get_tex0(s32, s32);
extern void draw_sprite_float(f32, f32, f32, f32, s32, s32, s32, s32, u64, u64);

/* Draws a strip of eight textured tiles across the top of the screen and another across the
   bottom. */
void loading_screen_borders_draw(void)
{
    u64 color = dying_moby_count;
    s32 first[8];
    s32 second[8];
    s32 i;

    gs_add_register_write(0x42, 0x8000000044ULL, 0);
    gs_add_register_write(0x47, 0x3004B, 0);
    loading_screen_border_width = loading_screen_border_fraction * (f32)screen_info[0];
    loading_screen_border_height = loading_screen_border_fraction * (f32)screen_info[1];
    loading_screen_border_tile_width = joint_transform_valid * (f32)screen_info[0] * 0.96f;
    memcpy(first, loading_screen_top_border_images, sizeof(first));
    for (i = 0; i < 8; i++) {
        D_002210B4 = (f32)i * loading_screen_border_width;
        draw_sprite_float(D_002210B4, D_002210B8, loading_screen_border_tile_width, D_002210C4,
                      0, 0, 0x40, 0x40, color, texture_cache_get_tex0(first[i], 1));
    }
    memcpy(second, loading_screen_bottom_border_images, sizeof(second));
    for (i = 0; i < 8; i++) {
        D_002210B4 = (f32)i * loading_screen_border_width;
        draw_sprite_float(D_002210B4, D_002210C0, loading_screen_border_tile_width, D_002210A8,
                      0, 0, 0x40, 0x40, color, texture_cache_get_tex0(second[i], 1));
    }
}

f32 loading_icon_heading_scale = 1.0f;

extern const s32 loading_screen_icon_images[];
extern const s32 loading_screen_item_icon_textures[];
extern s8 D_00212738[];
extern char loading_screen_match_text[][32];

extern s32 unlock_bit_is_set(u32);
extern void font_draw_scaled(f32, f32, u64, const char *, f32, s32);

/* Draws two headed groups of icons: a 2 by 4 grid showing those whose unlock bit is set, and a 2
   by 2 grid showing those whose D_00212738 byte is positive. */
void loading_screen_icons_draw(void)
{
    s32 images[2][4];
    s32 i, j, k;
    f32 w, h, dx, dy, x, y, row, left;

    loading_screen_border_width = loading_screen_border_fraction * (f32)screen_info[0];
    loading_screen_border_height = loading_screen_border_fraction * (f32)screen_info[1];
    w = (f32)screen_info[0] * 0.045f;
    h = (f32)screen_info[1] * 0.045f;
    y = loading_screen_border_height * 5.75f;
    memcpy(images, loading_screen_icon_images, sizeof(images));
    {
        u8 unlocked[2][4] = {
            { unlock_bit_is_set(2), unlock_bit_is_set(3), unlock_bit_is_set(4), unlock_bit_is_set(5) },
            { unlock_bit_is_set(6), unlock_bit_is_set(7), unlock_bit_is_set(8), unlock_bit_is_set(15) }
        };

        font_draw_scaled(100.0f, y, (s32)0x80808080, loading_screen_match_text[0], loading_icon_heading_scale, -1);
        y += h;
        dx = loading_screen_border_width * 0.125f;
        dy = loading_screen_border_height * 0.125f;
        for (i = 0; i < 2; i++) {
            x = 100.0f;
            row = y + (f32)i * (dy + h);
            for (j = 0; j < 4; j++) {
                if (unlocked[i][j]) {
                    draw_sprite_float(x, row, w, h, 0, 0, 32, 32, 0x80D6CBBEULL, texture_cache_get_tex0(images[i][j], 1));
                }
                x += dx + w;
            }
        }
        {
            s32 icons[2][2];
            memcpy(icons, loading_screen_item_icon_textures, sizeof(icons));
            {
                u8 owned[2][2] = {
                    { D_00212738[2] > 0, D_00212738[0] > 0 },
                    { D_00212738[1] > 0, D_00212738[3] > 0 }
                };

                left = loading_screen_border_width * 4.75f;
                y = loading_screen_border_height * 5.75f;
                font_draw_scaled(left, y, (s32)0x80808080, loading_screen_match_text[1], loading_icon_heading_scale, -1);
                y += h;
                for (k = 0; k < 2; k++) {
                    x = left + dx;
                    row = y + (f32)k * (dy + h);
                    for (j = 0; j < 2; j++) {
                        if (owned[k][j]) {
                            draw_sprite_float(x, row, w, h, 0, 0, 32, 32, 0x80D6CBBEULL, texture_cache_get_tex0(icons[k][j], 1));
                        }
                        x += dx + w;
                    }
                }
            }
        }
    }
}
