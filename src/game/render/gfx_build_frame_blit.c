/* cflags: -fno-sched-spec -fno-strength-reduce */
/* C from the PAL source src/pal/game/render/gfx_build_frame_blit.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x150];
    s16 frame_width;
    u8 pad152[0x154 - 0x152];
    s16 frame_format;
    s16 frame_page;
    u8 pad158[0x15A - 0x158];
    s16 x15A;
} DisplaySettings;

extern u64 frame_blit_setup_packet[];
extern DisplaySettings *active_display_settings;
extern s32 progressive_scan;
extern u8 widescreen_enabled[];

/* Builds a GIF packet that draws the frame buffer as a texture in 16 vertical strips. The height
   used depends on the argument or, when the first argument is zero, on a byte in the options. */
void gfx_build_frame_blit(s32 use_flag_argument, s32 full_height) {
    u64 *p;
    u64 *b;
    s32 flag;
    s32 w;
    s32 x;
    u64 lo;
    u64 hi;
    s32 i;

    b = frame_blit_setup_packet;
    b[0] = 0x308B400000000001ULL;
    b[1] = 0xEEE;
    b[2] = 0x30000;
    b[3] = 0x47;
    b[4] = 0x100000261ULL;
    b[5] = 0x14;
    b[6] = ((u64)active_display_settings->frame_page << 5) | ((u64)(((u16)active_display_settings->frame_width >> 6) & 0x3F) << 14) |
           ((u64)active_display_settings->frame_format << 20) | 0xEA8000000ULL;
    b[7] = 6;
    b[8] = 0x4400000000008010ULL;
    b[9] = 0x5353;
    flag = full_height;
    if (use_flag_argument == 0) {
        flag = widescreen_enabled[0] != 0;
    }
    if (flag) {
        x = active_display_settings->x15A;
    } else {
        x = active_display_settings->x15A * 0x73 / 0xA0;
    }
    w = x << 3;
    p = b + 10;
    lo = (u64)(0x7FF8 - w) << 16;
    hi = (u64)(w + 0x7FF8) << 16;
    for (i = 0; i < 16;) {
        if (progressive_scan != 0) {
            s32 next = i + 1;
            *p++ = i * active_display_settings->frame_width;
            *p++ = (i * 0x280 + 0x6BF8) | lo;
            *p++ = (next * active_display_settings->frame_width) | 0x1A000000;
            *p++ = (next * 0x280 + 0x6BF8) | hi;
            i = next;
        } else {
            s32 next = i + 1;
            *p++ = i * active_display_settings->frame_width;
            *p++ = ((i << 9) + 0x6FF8) | lo;
            *p++ = (next * active_display_settings->frame_width) | 0x1A000000;
            *p++ = ((next << 9) + 0x6FF8) | hi;
            i = next;
        }
    }
}
