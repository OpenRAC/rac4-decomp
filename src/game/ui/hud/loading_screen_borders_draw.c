#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

f32 loading_border_tile_width_fraction = 0.13f;
f32 loading_screen_border_fraction = 0.125f;
f32 loading_border_bottom_tile_height = 60.0f;
f32 loading_screen_border_width = 64.0f;
f32 loading_screen_border_height = 64.0f;
f32 loading_border_tile_x = 0.0f;
f32 loading_border_top_tile_y = 15.0f;
f32 loading_border_bottom_tile_y = 375.0f;
f32 loading_border_top_tile_height = 60.0f;
u64 loading_border_tile_color = 0xFFFFFFFF803C3C3CULL;

extern f32 loading_screen_border_tile_width;
extern s32 screen_info[];
extern const s32 loading_screen_top_border_images[];
extern const s32 loading_screen_bottom_border_images[];

extern void *memcpy(void *, const void *, u32);
extern void gs_add_register_write(s32, u64, s32);
extern s32 texture_cache_get_tex0(s32, s32);
extern void draw_sprite_float(s32, s32, s32, s32, u64, s32, f32, f32, f32, f32);

/* Draws a strip of eight textured tiles across the top of the screen and another across the
   bottom. */
void loading_screen_borders_draw(void)
{
    u64 color = loading_border_tile_color;
    s32 top_images[8];
    s32 bottom_images[8];
    s32 i;

    gs_add_register_write(0x42, 0x8000000044ULL, 0);
    gs_add_register_write(0x47, 0x3004B, 0);
    loading_screen_border_width = loading_screen_border_fraction * (f32)screen_info[0];
    loading_screen_border_height = loading_screen_border_fraction * (f32)screen_info[1];
    loading_screen_border_tile_width = loading_border_tile_width_fraction * (f32)screen_info[0] * 0.96f;
    memcpy(top_images, loading_screen_top_border_images, sizeof(top_images));
    for (i = 0; i < 8; i++) {
        loading_border_tile_x = (f32)i * loading_screen_border_width;
        draw_sprite_float(0, 0, 0x40, 0x40, color, texture_cache_get_tex0(top_images[i], 1),
                      loading_border_tile_x, loading_border_top_tile_y, loading_screen_border_tile_width, loading_border_top_tile_height);
    }
    memcpy(bottom_images, loading_screen_bottom_border_images, sizeof(bottom_images));
    for (i = 0; i < 8; i++) {
        loading_border_tile_x = (f32)i * loading_screen_border_width;
        draw_sprite_float(0, 0, 0x40, 0x40, color, texture_cache_get_tex0(bottom_images[i], 1),
                      loading_border_tile_x, loading_border_bottom_tile_y, loading_screen_border_tile_width, loading_border_bottom_tile_height);
    }
}
