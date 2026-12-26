#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

#define F(p, T, o) (*(T *)((u8 *)(p) + (o)))

/* Display state: GS display and drawing registers (reached by offset), then the screen setup. */
typedef struct {
    u8 pad0[0x150];
    s16 frame_width;
    s16 frame_height;
    s16 frame_format;
    s16 frame_page;
    s16 display_width;
    s16 display_height;
    s16 f15C;
    s16 f15E;
    u8 pad160[4];
    s16 f164;
    u8 pad166[2];
    s16 display_x;
    s16 display_y;
    s16 depth_format;
    s16 depth_page;
    s32 f170;
} DisplaySettings;

extern DisplaySettings display_settings;
extern DisplaySettings *active_display_settings;
extern s32 progressive_scan;
extern s32 vram_layout_pal[];
extern s32 screen_display_offset_x;
extern s32 screen_display_offset_y;
extern s32 gfx_display_magnify_x;
extern s32 gfx_display_magnify_y;
extern s32 gfx_display_area_width;
extern s32 gfx_display_area_height;
extern s32 D_0021DB40;
extern s32 D_0021DB44;
extern s32 D_0021DB48;
extern s32 D_0021DB4C;
extern s32 D_0021DB50;
extern s32 D_0021DB54;
extern u64 frame_composite_packet[];
extern u64 D_0020BD30[];
extern u64 screen_copy_packet[];
extern u64 screen_copy_packet_flagged[];
extern u64 screen_fill_gif_packet[];
extern u64 screen_fade_gif_packet[];
extern u64 shadow_volume_gif_packet[];

extern void sceGsDefDispEnv(DisplaySettings *, s16, s16, s16, s16, s16);
extern s32 sce_gs_set_def_draw_env(void *, s16, s16, s16, s16, s16);
extern void gfx_build_frame_blit(s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void flush_cache(s32);

static inline u64 withFrameBase(u64 frame, u64 base)
{
    return (frame & ~0x1FFULL) | (base & 0x1FFULL);
}

/* Set up the display and both drawing environments, then build the screen packets. */
void gfx_init_display(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u64 *b;
    u64 *p2;
    u64 *p3;
    u64 *p4;
    u64 *p5;
    DisplaySettings *d;
    s32 i2;
    s32 i3;
    s32 i4;
    s32 i5;
    s32 addr;

    display_settings.frame_width = arg0;
    display_settings.frame_height = arg1;
    display_settings.f15C = 1;
    display_settings.depth_format = 0x31;
    display_settings.f15E = vram_layout_pal[0] >> 13;
    display_settings.frame_page = vram_layout_pal[1] >> 13;
    display_settings.depth_page = vram_layout_pal[2] >> 13;
    active_display_settings = &display_settings;
    display_settings.f170 = 0;
    display_settings.display_width = arg2;
    display_settings.display_height = arg3;
    display_settings.display_x = arg4;
    display_settings.display_y = arg5;
    display_settings.frame_format = 0;
    display_settings.f164 = 0;
    sceGsDefDispEnv(&display_settings, 1, arg2, arg3, arg4, arg5);
    F(active_display_settings, u64, 0x10) = withFrameBase(F(active_display_settings, u64, 0x10), display_settings.f15E);
    if (progressive_scan != 0) {
        F(active_display_settings, u64, 0x18) = 0x001BF4FF00834140ULL;
    }
    d = active_display_settings;
    screen_display_offset_x = F(d, u64, 0x18) & 0xFFF;
    screen_display_offset_y = (F(d, u64, 0x18) >> 12) & 0x7FF;
    gfx_display_magnify_x = (F(d, u64, 0x18) >> 23) & 0xF;
    gfx_display_magnify_y = (F(d, u64, 0x18) >> 27) & 0x3;
    gfx_display_area_width = (F(d, u64, 0x18) >> 32) & 0xFFF;
    gfx_display_area_height = (F(d, u64, 0x18) >> 44) & 0x7FF;
    D_0021DB40 = screen_display_offset_x;
    D_0021DB44 = screen_display_offset_y;
    D_0021DB48 = gfx_display_magnify_x;
    D_0021DB4C = gfx_display_magnify_y;
    D_0021DB50 = gfx_display_area_width;
    D_0021DB54 = gfx_display_area_height;
    sce_gs_set_def_draw_env((u8 *)d + 0x40, display_settings.frame_format, display_settings.frame_width, display_settings.frame_height, 3, display_settings.depth_format);
    F(active_display_settings, u64, 0x40) = withFrameBase(F(active_display_settings, u64, 0x40), display_settings.frame_page);
    F(active_display_settings, u64, 0x50) = (u64)display_settings.depth_page | ((u64)(display_settings.depth_format & 0xF) << 24);
    F(active_display_settings, u128, 0x30) = 0;
    F(active_display_settings, u64, 0x30) = (F(active_display_settings, u64, 0x30) & ~0x7FFFULL) | 8;
    F(active_display_settings, u64, 0x30) |= 0x8000;
    F(active_display_settings, u64, 0x30) = (F(active_display_settings, u64, 0x30) & 0x0FFFFFFFFFFFFFFFULL) | 0x1000000000000000ULL;
    F(active_display_settings, u64, 0x38) = (F(active_display_settings, u64, 0x38) & ~0xFULL) | 0xE;
    sce_gs_set_def_draw_env((u8 *)active_display_settings + 0xD0, display_settings.f15C, display_settings.display_width, display_settings.display_height, 0, 0);
    F(active_display_settings, u64, 0xD0) = withFrameBase(F(active_display_settings, u64, 0xD0), display_settings.f15E);
    F(active_display_settings, u64, 0xE0) = 0x100000000ULL;
    F(active_display_settings, u128, 0xC0) = 0;
    F(active_display_settings, u64, 0xC0) = (F(active_display_settings, u64, 0xC0) & ~0x7FFFULL) | 8;
    F(active_display_settings, u64, 0xC0) |= 0x8000;
    F(active_display_settings, u64, 0xC0) = (F(active_display_settings, u64, 0xC0) & 0x0FFFFFFFFFFFFFFFULL) | 0x1000000000000000ULL;
    F(active_display_settings, u64, 0xC8) = (F(active_display_settings, u64, 0xC8) & ~0xFULL) | 0xE;

    b = frame_composite_packet;
    b[0] = 0x40AB400000000001ULL;
    b[1] = 0xEEEE;
    b[2] = 0x30000;
    b[3] = 0x47;
    b[4] = 5;
    b[5] = 8;
    b[6] = 0x100000261ULL;
    b[7] = 0x14;
    b[8] = ((u64)active_display_settings->frame_page << 5) | ((u64)(((u16)active_display_settings->frame_width >> 6) & 0x3F) << 14) |
           ((u64)active_display_settings->frame_format << 20) | 0xEA8000000ULL;
    b[9] = 6;
    b[10] = 0x4400000000008010ULL;
    b[11] = 0x5353;
    if (progressive_scan != 0) {
        s32 k = 12;
        s32 j;

        for (j = 0; j < 16;) {
            s32 next = j + 1;
            s32 x0;
            s32 x1;

            b[k++] = j * active_display_settings->frame_width;
            x0 = j * 0x280 + 0x7FF8;
            b[k++] = (x0 - (active_display_settings->display_width << 3)) | ((u64)(0x7FF8 - (active_display_settings->display_height << 3)) << 16);
            b[k++] = (next * active_display_settings->frame_width) | ((u64)active_display_settings->frame_height << 20);
            x1 = next * 0x280 + 0x7FF8;
            b[k++] = (x1 - (active_display_settings->display_width << 3)) | ((u64)((active_display_settings->display_height << 3) + 0x7FF8) << 16);
            j = next;
        }
    } else {
        s32 k = 12;
        s32 j;

        for (j = 0; j < 16;) {
            s32 next = j + 1;
            s32 x0;
            s32 x1;

            b[k++] = j * active_display_settings->frame_width;
            x0 = j * active_display_settings->display_width + 0x7FF8;
            b[k++] = (x0 - (active_display_settings->display_width << 3)) | ((u64)(0x7FF8 - (active_display_settings->display_height << 3)) << 16);
            b[k++] = (next * active_display_settings->frame_width) | ((u64)active_display_settings->frame_height << 20);
            x1 = next * active_display_settings->display_width + 0x7FF8;
            b[k++] = (x1 - (active_display_settings->display_width << 3)) | ((u64)((active_display_settings->display_height << 3) + 0x7FF8) << 16);
            j = next;
        }
    }
    b[76] = 0x4400000000008001ULL;
    b[77] = 0x4410;
    b[78] = 0x181;
    b[79] = 0x80000000ULL;
    b[80] = (0x7FF8 - (active_display_settings->display_width << 3)) | ((u64)(0x7FF8 - (active_display_settings->display_height << 3)) << 16);
    b[81] = (0x7FF8 - (active_display_settings->display_width << 3)) | ((u64)((active_display_settings->display_height << 3) + 0x7FF8) << 16);
    gfx_build_frame_blit(0, 0);

    b = D_0020BD30;
    b[0] = 0x408B400000000001ULL;
    b[1] = 0xEEEE;
    b[2] = 0x31001;
    b[3] = 0x47;
    b[4] = 5;
    b[5] = 8;
    b[6] = 0x100000261ULL;
    b[7] = 0x14;
    b[8] = ((u64)active_display_settings->frame_page << 5) | ((u64)(((u16)active_display_settings->frame_width >> 6) & 0x3F) << 14) |
           ((u64)active_display_settings->frame_format << 20) | 0xEA8000000ULL;
    b[9] = 6;
    b[10] = 0x4400000000008010ULL;
    b[11] = 0x5353;
    p2 = b + 12;
    for (i2 = 0; i2 < 16; i2++) {
        *p2++ = i2 << 9;
        *p2++ = ((i2 << 9) + 0x6FFC) | ((u64)(0x7FFC - (active_display_settings->frame_height << 3)) << 16);
        *p2++ = ((i2 + 1) << 9) | ((u64)active_display_settings->frame_height << 20);
        *p2++ = (((i2 + 1) << 9) + 0x6FFC) | ((u64)((active_display_settings->frame_height << 3) + 0x7FFC) << 16);
    }

    b = screen_copy_packet;
    b[0] = 0x1000000000000001ULL;
    b[1] = 0xE;
    b[2] = 0x30000;
    b[3] = 0x47;
    b[4] = 0x2400000000008001ULL;
    b[5] = 0x10;
    b[6] = 0x106;
    b[7] = 0x80000000ULL;
    b[8] = 0x2400000000008010ULL;
    b[9] = 0x44;
    p3 = b + 10;
    for (i3 = 0; i3 < 16; i3++) {
        *p3++ = ((i3 << 9) + 0x6FF8) | ((u64)(0x7FF8 - (active_display_settings->frame_height << 3)) << 16);
        *p3++ = (((i3 + 1) << 9) + 0x6FF8) | ((u64)((active_display_settings->frame_height << 3) + 0x7FF8) << 16);
    }
    copy_aligned(screen_copy_packet_flagged, screen_copy_packet, 0x150);

    b = screen_fill_gif_packet;
    p4 = b + 8;
    for (i4 = 0; i4 < 16; i4++) {
        *p4++ = ((i4 << 9) + 0x6FF8) | ((u64)(0x7FF8 - (active_display_settings->frame_height << 3)) << 16);
        *p4++ = (((i4 + 1) << 9) + 0x6FF8) | ((u64)((active_display_settings->frame_height << 3) + 0x7FF8) << 16);
    }

    b = screen_fade_gif_packet;
    p5 = b + 8;
    for (i5 = 0; i5 < 16; i5++) {
        if (progressive_scan != 0) {
            *p5++ = (i5 * 0x280 + 0x6BF8) | ((u64)(0x7FF8 - (active_display_settings->display_height << 3)) << 16);
            *p5++ = ((i5 + 1) * 0x280 + 0x6BF8) | ((u64)((active_display_settings->display_height << 3) + 0x7FF8) << 16);
        } else {
            *p5++ = ((i5 << 9) + 0x6FF8) | ((u64)(0x7FF8 - (active_display_settings->display_height << 3)) << 16);
            *p5++ = (((i5 + 1) << 9) + 0x6FF8) | ((u64)((active_display_settings->display_height << 3) + 0x7FF8) << 16);
        }
    }

    addr = vram_layout_pal[1];
    shadow_volume_gif_packet[2] = ((s64)addr >> 13) | 0xFFFFFF00080000ULL;
    shadow_volume_gif_packet[10] = (u64)((addr >> 8) | 0x24020000) | 0x640000000ULL;
    flush_cache(0);
}
