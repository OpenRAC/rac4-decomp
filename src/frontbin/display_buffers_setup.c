/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"
#include "names/core.h"
#include "names/frontbin.h"
#include "names/resident_data.h"

extern Clip screen_clip_rect;
extern u64 vram_clear_image_buffer[];
extern void func_00457F50(s32, s32, s32, s32, s32, s32);
extern void func_00447008(void);
extern void func_00458AB0(void);
extern void func_00458B48(s32);
extern void func_00458A88(void);
extern void func_00452C88(void *, s32, s32);
extern void func_004F73E8(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void display_buffers_setup(s32 clear)
{
    s32 w, h, i, count;
    u64 image[12];

    flush_cache(0);
    if (game_settings[0] == 1) {
        vram_layout[0] = 0;
        vram_layout[2] = 0x100000;
        vram_layout[1] = 0x1E0000;
        vram_layout[3] = 0x2C0000;
        func_00457F50(512, 448, 512, 512, 4, 0);
    } else if (progressive_scan) {
        vram_layout[0] = 0;
        vram_layout[2] = 0x118000;
        vram_layout[1] = 0x1E8000;
        vram_layout[3] = 0x2C0000;
        func_00457F50(512, 416, 640, 448, 0, 0);
    } else {
        vram_layout[0] = 0;
        vram_layout[2] = 0x118000;
        vram_layout[1] = 0x1E8000;
        vram_layout[3] = 0x2C0000;
        func_00457F50(512, 416, 512, 448, 0, 0);
    }

    vram_layout[4] = vram_layout[3];
    vram_layout[5] = vram_layout[3] + 0x100;
    vram_layout[6] = vram_layout[3] + 0x500;
    vram_layout[7] = vram_layout[3] + 0xD00;
    vram_layout[8] = vram_layout[3] + 0x1500;
    vram_layout[9] = vram_layout[3] + 0x1D00;
    vram_layout[10] = vram_layout[3] + 0x2500;
    vram_layout[11] = vram_layout[3] + 0x3100;

    w = display_settings.width;
    h = display_settings.height;
    screen_info[0] = w;
    screen_info[1] = h;
    screen_info[2] = w >> 1;
    screen_info[3] = h >> 1;
    screen_info[4] = (2048 - screen_info[2]) << 4;
    screen_info[5] = (2048 - screen_info[3]) << 4;
    screen_info[6] = (2048 + screen_info[2]) << 4;
    screen_info[7] = (2048 + screen_info[3]) << 4;

    func_00447008();
    screen_clip_rect.left = 0;
    screen_clip_rect.right = screen_info[0] - 1;
    screen_clip_rect.top = 0;
    screen_clip_rect.bottom = screen_info[1] - 1;

    frame_env_gif_packet[4] = frame_env_gif_packet[2] = ((s64)vram_layout[1] >> 13) | ((u64)(screen_info[0] >> 6) << 16);
    frame_env_gif_packet[8] = frame_env_gif_packet[6] = (vram_layout[2] >> 13) | 0x1000000;
    frame_env_gif_packet[10] = (u64)screen_info[4] | ((u64)screen_info[5] << 32);
    frame_env_gif_packet[12] = (u64)screen_info[4] | ((u64)screen_info[5] << 32);
    scissor_gif_packet[2] = ((u64)screen_clip_rect.right << 16) | ((u64)screen_clip_rect.bottom << 48);
    scissor_gif_packet[4] = ((u64)screen_clip_rect.right << 16) | ((u64)screen_clip_rect.bottom << 48);
    D_00171760[0] = D_001716F0[0] = frame_env_gif_packet[6] | ((u64)1 << 32);

    if (clear) {
        vram_alloc_base = vram_alloc_ptr = vram_layout[11];
        flush_cache(0);
        graphics_wait_paths_idle(0, 0);
        flush_cache(0);
        func_00458AB0();
        func_00458B48(0);
        flush_cache(0);
        graphics_wait_paths_idle(0, 0);
        func_00458A88();
        func_00452C88(vram_clear_image_buffer, 0, 0x1000);
        count = (display_settings.bufferWidth * display_settings.bufferHeight) >> 10;
        for (i = 0; i < count; i++) {
            sce_gs_set_def_load_image(image, i << 4, 1, 0, 0, 0, 32, 32);
            flush_cache(0);
            sceGsExecLoadImage(image, vram_clear_image_buffer);
            graphics_wait_paths_idle(0, 0);
        }
    }
    func_004F73E8();
}
