#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void flush_cache(s32);
extern int graphics_wait_paths_idle(s32, s32);
extern void sce_gs_set_def_load_image(void *, s32, s32, s32, s32, s32, s32, s32);
extern void sceGsExecLoadImage(void *, void *);
extern void screen_info_update_pixel_size(void);
extern void gfx_init_display(s32, s32, s32, s32, s32, s32);
extern void display_env_apply(void);
extern void gfx_put_draw_env(void);
extern void screen_copy_buffer_draw(s32);
extern void func_L00_00722328(void);
extern void fill_words(void *, s32, s32);

extern s32 game_settings[];
extern s32 vram_layout[];
extern s32 screen_info[];
extern s16 display_settings[];
extern s32 view_fog[];
extern s64 frame_env_gif_packet[];
extern s64 scissor_gif_packet[];
extern s64 D_00171760[];
extern s64 D_001716F0[];
extern s32 vram_alloc_base;
extern char D_00240000[];
s32 progressive_scan = 0;
s32 vram_alloc_ptr = 0;

/* Configure the frame buffers and optionally clear the display tiles. */
void display_buffers_setup_l01(s32 clear)
{
    s64 packet[12];
    s32 base, i, count;
    s64 frame, depth;

    flush_cache(0);
    if (game_settings[0] == 1) {
        vram_layout[2] = 0x100000;
        vram_layout[1] = 0x1E0000;
        vram_layout[3] = 0x2C0000;
        vram_layout[0] = 0;
        gfx_init_display(0x200, 0x1C0, 0x200, 0x200, 4, 0);
    } else if (progressive_scan) {
        vram_layout[2] = 0x118000;
        vram_layout[1] = 0x1E8000;
        vram_layout[3] = 0x2C0000;
        vram_layout[0] = 0;
        gfx_init_display(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
    } else {
        vram_layout[2] = 0x118000;
        vram_layout[1] = 0x1E8000;
        vram_layout[3] = 0x2C0000;
        vram_layout[0] = 0;
        gfx_init_display(0x200, 0x1A0, 0x200, 0x1C0, 0, 0);
    }
    base = vram_layout[3];
    vram_layout[4] = base;
    vram_layout[5] = base + 0x100;
    vram_layout[6] = base + 0x500;
    vram_layout[7] = base + 0xD00;
    vram_layout[8] = base + 0x1500;
    vram_layout[9] = base + 0x1D00;
    vram_layout[10] = base + 0x2500;
    vram_layout[11] = base + 0x3100;
    screen_info[0] = display_settings[0xA8];
    screen_info[1] = display_settings[0xA9];
    screen_info[2] = screen_info[0] >> 1;
    screen_info[3] = screen_info[1] >> 1;
    screen_info[4] = (0x800 - screen_info[2]) << 4;
    screen_info[5] = (0x800 - screen_info[3]) << 4;
    screen_info[6] = (screen_info[2] + 0x800) << 4;
    screen_info[7] = (screen_info[3] + 0x800) << 4;
    screen_info_update_pixel_size();

    /* Register packing adapted from rac3-decomp func_L39_00587A30. */
    view_fog[0x90] = 0;
    view_fog[0x91] = screen_info[0] - 1;
    view_fog[0x92] = 0;
    view_fog[0x93] = screen_info[1] - 1;
    frame = ((s64)vram_layout[1] >> 13) | ((s64)(screen_info[0] >> 6) << 16);
    frame_env_gif_packet[2] = frame;
    depth = (vram_layout[2] >> 13) | 0x1000000;
    frame_env_gif_packet[4] = frame;
    frame_env_gif_packet[10] = screen_info[4] | ((s64)screen_info[5] << 32);
    frame_env_gif_packet[6] = depth;
    frame_env_gif_packet[8] = depth;
    frame_env_gif_packet[12] = screen_info[4] | ((s64)screen_info[5] << 32);
    scissor_gif_packet[2] = ((s64)view_fog[0x91] << 16) | ((s64)view_fog[0x93] << 48);
    scissor_gif_packet[4] = ((s64)view_fog[0x91] << 16) | ((s64)view_fog[0x93] << 48);
    D_001716F0[0] = depth | ((s64)0x8000 << 17);
    D_00171760[0] = depth | ((s64)0x8000 << 17);
    if (clear) {
        vram_alloc_base = vram_alloc_ptr = vram_layout[11];
        flush_cache(0);
        graphics_wait_paths_idle(0, 0);
        flush_cache(0);
        gfx_put_draw_env();
        screen_copy_buffer_draw(0);
        flush_cache(0);
        graphics_wait_paths_idle(0, 0);
        display_env_apply();
        fill_words(D_00240000 + 0x3800, 0, 0x1000);
        count = (display_settings[0xAC] * display_settings[0xAD]) >> 10;
        for (i = 0; i < count; i++) {
            sce_gs_set_def_load_image(packet, (s16)(i << 4), 1, 0, 0, 0, 0x20, 0x20);
            flush_cache(0);
            sceGsExecLoadImage(packet, D_00240000 + 0x3800);
            graphics_wait_paths_idle(0, 0);
        }
    }
    func_L00_00722328();
}
