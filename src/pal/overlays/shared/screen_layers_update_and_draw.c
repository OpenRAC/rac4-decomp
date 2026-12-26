#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Obj {
    u8 pad0[0x62];
    s8 x62;
    u8 pad63[4];
    u8 x67;
    union {
        u16 h;
        u8 b[2];
    } x68;
    u8 pad6A[0x22];
    u8 x8C;
} Obj;

typedef struct Cam {
    u128 x0;
    u8 pad10[0x10];
    u8 x20[1];
} Cam;

extern Obj screen_layer_settings;
// Initial value from level 00; each level sharing this code holds its own pointer here.
Obj *D_002203B4 = &screen_layer_settings;
extern u8 *dma_packet_ptr;
extern Cam camera_position_l00_menu;
extern s32 screen_overlay_texture_address;
extern u8 screen_tint_red_l00;
extern u8 screen_tint_green;
extern u8 screen_tint_blue;
extern u8 screen_tint_alpha;
extern u8 screen_layers_enabled;

extern s32 class_vtable_get_kind0(s32 a, s32 b);
extern void screen_layers_drift_update(u128 a, u8 *b);
extern void screen_layers_wander_update(void);
extern void screen_layers_update_wave_motion(void);
extern void screen_draw_buffer_overlay(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);

typedef union Col {
    s32 w;
    u8 c[4];
} Col;

typedef struct Rect {
    s32 v[8];
} Rect;

typedef struct { f32 v[1]; } FTab;
extern FTab screen_layer_phases;

extern s32 screen_layer_build(s32, Col *, Rect *, s32);
extern u64 texture_cache_get_tex0(s32, s32);
extern void screen_layer_draw_strip(u64 **, s32, s32, s32, s32, Rect *);

#define PUT(v) (*(*pp)++ = (u64)(v))

void screen_layer_draw(u64 **pp, s32 idx) {
    Col col[2];
    Rect rc[2];
    s32 k;

    if (D_002203B4->x68.b[idx] == 0) {
        return;
    }
    if (screen_layer_build(idx, col, rc, 1) == 0) {
        return;
    }
    k = 1;
    if (screen_layer_phases.v[idx] > 0.5f) {
        k = 0;
    }
    PUT(0x1000000000000007ULL);
    PUT(0xE);
    PUT((u64)(screen_overlay_texture_address >> 13) | 0x40000);
    PUT(0x4D);
    PUT(0);
    PUT(0x19);
    PUT(0);
    PUT(9);
    PUT(texture_cache_get_tex0(D_002203B4->x68.b[idx], 1));
    PUT(7);
    PUT(0x60);
    PUT(0x15);
    PUT(0x33001);
    PUT(0x48);
    PUT(((u64)col[k].c[3] << 32) | 0xA8);
    PUT(0x43);
    PUT(0x2400000000000001ULL);
    PUT(1);
    PUT((u32)((col[k].w & 0xFFFFFF) | 0x80000000));
    PUT(0x35C);
    screen_layer_draw_strip(pp, 0, 0, 0x1000, 0xE00, &rc[k]);
    k ^= 1;
    PUT(0x1000000000000001ULL);
    PUT(0xE);
    PUT(((u64)col[k].c[3] << 32) | 0x68);
    PUT(0x43);
    PUT(0x2400000000000001ULL);
    PUT(1);
    PUT((u32)((col[k].w & 0xFFFFFF) | 0x80000000));
    PUT(0x35C);
    screen_layer_draw_strip(pp, 0, 0, 0x1000, 0xE00, &rc[k]);
    PUT(0x1000000000008001ULL);
    PUT(0xE);
    PUT(0);
    PUT(0x3F);
}

// Draws two elements through `screen_draw_buffer_overlay`; the second one writes its packet at `dma_packet_ptr` through `screen_layer_draw`.
void screen_layers_update_and_draw(void) {
    u8 *pk;
    u8 *start;
    s32 i;
    u32 n;

    if (class_vtable_get_kind0(0x2022, 0x50) == 0) {
        screen_layers_drift_update(camera_position_l00_menu.x0, camera_position_l00_menu.x20);
        screen_layers_wander_update();
        screen_layers_update_wave_motion();
    }
    if (D_002203B4->x62 >= 0) {
        screen_draw_buffer_overlay(screen_overlay_texture_address, 0x100, 0x100, D_002203B4->x67 != 0, 0, screen_tint_alpha,
                      (screen_tint_blue << 16) | (screen_tint_green << 8) | screen_tint_red_l00, -1);
    }
    if (screen_layers_enabled != 0 && D_002203B4->x68.h != 0) {
        start = dma_packet_ptr + 0x10;
        pk = start;
        *(u64 *)(dma_packet_ptr + 0x10) = 0x1000000000000008;
        pk += 8;
        *(u64 *)pk = 0xE;
        pk += 8;
        for (i = 0; i < 2; i++) {
            screen_layer_draw((u64 **)&pk, i);
        }
        n = (u32)(pk - start) >> 4;
        ((u32 *)dma_packet_ptr)[0] = n | 0x10000000;
        ((u32 *)dma_packet_ptr)[1] = 0;
        ((u32 *)dma_packet_ptr)[2] = 0;
        ((u32 *)dma_packet_ptr)[3] = n | 0x50000000;
        dma_packet_ptr += (n << 4) + 0x10;
        screen_draw_buffer_overlay(screen_overlay_texture_address, 0x100, 0xE0, D_002203B4->x8C != 0, 1, 0x80, 0x808080, 0xFFFF);
    }
}
