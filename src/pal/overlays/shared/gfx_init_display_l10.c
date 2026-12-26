#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_10.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 vram_layout_pal[];
extern void flush_cache(s32);
extern void sce_gs_set_def_load_image(void *, s16, s16, s16, s32, s32, s16, s16);
extern s32 sceGsExecLoadImage(u64 *, u64 *);
/* PAL 0x131A84 clears the result register on the exit path. */
extern s32 graphics_wait_paths_idle(s32, s32);

extern s32 game_settings[], progressive_scan, screen_info[], display_setup_clip_view[];
extern s16 display_settings[];
extern s64 frame_env_gif_packet[], scissor_gif_packet[], D_00171770[], D_001717E0[];
extern s32 vram_alloc_ptr;
extern s32 vram_alloc_base;
extern u64 display_setup_image[];
extern void gfx_init_display(s32, s32, s32, s32, s32, s32);
extern void screen_info_update_pixel_size(void);
extern void gfx_put_draw_env_pal(void);
extern void screen_copy_buffer_draw(s32);
extern void display_env_apply(void);
extern void fill_words(void *, s32, s32);
extern void func_L00_006F91C0(void);
enum { KiB = 1024 };

static __inline__ void set_buffer_offsets(s32 depth, s32 back) {
    vram_layout_pal[0] = 0;
    vram_layout_pal[2] = depth;
    vram_layout_pal[1] = back;
    vram_layout_pal[3] = 2816 * KiB;
}

/* Set up the frame buffers and drawing bounds. The optional block clears VRAM in 32 x 32 tiles. */
void gfx_init_display_l10(s32 init) {
    u64 packet[12];
    s32 i, tiles;
    enum { formatShift = 24 };

    flush_cache(0);
    if (game_settings[0] == 1) {
        set_buffer_offsets(1024 * KiB, 1920 * KiB);
        gfx_init_display(512, 448, 512, 512, 4, 0);
    } else if (progressive_scan) {
        set_buffer_offsets(1120 * KiB, 1952 * KiB);
        gfx_init_display(512, 416, 640, 448, 0, 0);
    } else {
        set_buffer_offsets(1120 * KiB, 1952 * KiB);
        gfx_init_display(512, 416, 512, 448, 0, 0);
    }

    /* Frame and texture buffer offsets in bytes. */
    vram_layout_pal[4] = vram_layout_pal[3];
    vram_layout_pal[5] = vram_layout_pal[4] + 0x100;
    vram_layout_pal[6] = vram_layout_pal[5] + 0x400;
    vram_layout_pal[7] = vram_layout_pal[6] + 0x800;
    vram_layout_pal[8] = vram_layout_pal[7] + 0x800;
    vram_layout_pal[9] = vram_layout_pal[8] + 0x800;
    vram_layout_pal[10] = vram_layout_pal[9] + 0x800;
    vram_layout_pal[11] = vram_layout_pal[10] + 0xc00;

    /* Viewport size and the two corners in 12.4 fixed point. */
    screen_info[0] = display_settings[168];
    screen_info[1] = display_settings[169];
    screen_info[2] = screen_info[0] >> 1;
    screen_info[3] = screen_info[1] >> 1;
    screen_info[4] = (2048 - screen_info[2]) << 4;
    screen_info[5] = (2048 - screen_info[3]) << 4;
    screen_info[6] = (2048 + screen_info[2]) << 4;
    screen_info[7] = (2048 + screen_info[3]) << 4;
    screen_info_update_pixel_size();
    display_setup_clip_view[144] = 0;
    display_setup_clip_view[146] = 0;
    display_setup_clip_view[145] = screen_info[0] - 1;
    display_setup_clip_view[147] = screen_info[1] - 1;

    /* Both drawing contexts use the same frame and depth buffers. */
    frame_env_gif_packet[2] = ((s64)vram_layout_pal[1] >> 13) | ((s64)(screen_info[0] >> 6) << 16);
    frame_env_gif_packet[4] = ((s64)vram_layout_pal[1] >> 13) | ((s64)(screen_info[0] >> 6) << 16);
    frame_env_gif_packet[6] = (vram_layout_pal[2] >> 13) | (1 << formatShift);
    frame_env_gif_packet[8] = (vram_layout_pal[2] >> 13) | (1 << formatShift);
    frame_env_gif_packet[10] = screen_info[4] | ((s64)screen_info[5] << 32);
    frame_env_gif_packet[12] = screen_info[4] | ((s64)screen_info[5] << 32);
    scissor_gif_packet[2] = ((s64)display_setup_clip_view[145] << 16) | ((s64)display_setup_clip_view[147] << 48);
    scissor_gif_packet[4] = ((s64)display_setup_clip_view[145] << 16) | ((s64)display_setup_clip_view[147] << 48);
    D_001717E0[0] = D_00171770[0] = frame_env_gif_packet[6] | ((s64)1 << 32);

    if (init) {
        vram_alloc_ptr = vram_layout_pal[11];
        vram_alloc_base = vram_layout_pal[11];
        flush_cache(0);
        graphics_wait_paths_idle(0, 0);
        flush_cache(0);
        gfx_put_draw_env_pal();
        screen_copy_buffer_draw(0);
        flush_cache(0);
        graphics_wait_paths_idle(0, 0);
        display_env_apply();
        fill_words(display_setup_image, 0, 4096);
        tiles = (display_settings[172] * display_settings[173]) >> 10;
        for (i = 0; i < tiles; i++) {
            sce_gs_set_def_load_image(packet, i << 4, 1, 0, 0, 0, 32, 32);
            flush_cache(0);
            sceGsExecLoadImage(packet, display_setup_image);
            graphics_wait_paths_idle(0, 0);
        }
    }
    func_L00_006F91C0();
}
