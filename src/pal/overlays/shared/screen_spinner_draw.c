#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 D_L00_0023EBA0[];
extern u8 language_setting[];
extern s32 D_L00_004B18F8[];
extern s32 D_L00_0022228C;

extern void texture_uploads_frame_begin(s32);
extern void gs_add_register_write(s32, u64, s32);
extern s32 hud_id_find_index(s32);
extern void screen_texture_draw(s32, s32, s32, s32, s32, s32);
extern s64 hud_texture_get_tex0(s32);
/* EABI passes the four coordinates and angle in the floating-point registers. */
extern void gfx_draw_rotated_sprite(f32, f32, f32, f32, s32, s32, u64, f32);
extern void dma_close_draw_section(void);

void screen_spinner_draw(void)
{
    texture_uploads_frame_begin(0);
    gs_add_register_write(0x42, 0x8000000044ULL, 0);
    gs_add_register_write(0x47, 0x5360B, 0);
    if (D_L00_0023EBA0[0] == 2) {
        s32 y = D_L00_004B18F8[language_setting[0]];
        f32 size = 272.0f;
        f32 angle;
        f32 center;

        gs_add_register_write(0x47, 0x2004B, 0);
        screen_texture_draw(hud_id_find_index(30001), 223, y, 64, 64, 128);
        angle = (f32)(D_L00_0022228C % 55) * -6.2831854820251465f / 55.0f;
        center = (f32)((y + 32) << 4);
        gfx_draw_rotated_sprite(4080.0f, center, size, size, 64, 64, hud_texture_get_tex0(hud_id_find_index(30002)), angle);
    }
    dma_close_draw_section();
}
