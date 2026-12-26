/* cflags: -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x62];
    s8 f62;
    u8 pad63[4];
    u8 f67;
    u16 layer_textures;
    u8 pad6A[0x22];
    u8 f8C;
} ScreenLayerSettings;

ScreenLayerSettings *active_screen_layer_settings = 0;
u8 screen_tint_blue = 0;
extern u8 screen_tint_green[], screen_tint_red[], screen_tint_alpha[], screen_layers_enabled[];
extern vu0_q camera_position_l00_menu[];
extern void *screen_overlay_texture_address;
extern u32 *dma_packet_ptr;

extern s32 class_vtable_get_kind0(s32, s32);
extern void screen_layers_drift_update(vu0_q, vu0_q *);
extern void screen_layers_wander_update(void);
extern void screen_layers_update_wave_motion(void);
extern void screen_layer_draw(s64 **, s32);
extern void screen_draw_buffer_overlay(void *, s32, s32, s32, s32, s32, u32, s32);

/* Update the display effect and emit its optional overlay packet. */
void screen_layers_update_and_draw(void) {
    ScreenLayerSettings *state;
    if (!class_vtable_get_kind0(0x2022, 0x50)) {
        screen_layers_drift_update(camera_position_l00_menu[0], camera_position_l00_menu + 2);
        screen_layers_wander_update();
        screen_layers_update_wave_motion();
    }
    state = active_screen_layer_settings;
    if (state->f62 >= 0) {
        u32 color = (screen_tint_blue << 16) | (screen_tint_green[0] << 8) | screen_tint_red[0];
        screen_draw_buffer_overlay(screen_overlay_texture_address, 0x100, 0x100, state->f67 != 0,
                     0, screen_tint_alpha[0], color, -1);
    }
    if (screen_layers_enabled[0] && active_screen_layer_settings->layer_textures) {
        s64 *start = (s64 *)(dma_packet_ptr + 4);
        s64 *write = start;
        s32 i;
        u32 count;
        *write++ = 0x1000000000000008UL;
        *write++ = 0xE;
        for (i = 0; i < 2; ++i) {
            screen_layer_draw(&write, i);
        }
        count = (u32)((u8 *)write - (u8 *)start) >> 4;
        dma_packet_ptr[0] = 0x10000000 | count;
        dma_packet_ptr[1] = 0;
        dma_packet_ptr[2] = 0;
        dma_packet_ptr[3] = 0x50000000 | count;
        dma_packet_ptr += count * 4 + 4;
        screen_draw_buffer_overlay(screen_overlay_texture_address, 0x100, 0xD0, active_screen_layer_settings->f8C != 0,
                     1, 0x80, 0x808080, 0xFFFF);
    }
}
