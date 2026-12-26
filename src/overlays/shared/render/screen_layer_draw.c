#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct ScreenLayerSettings {
    u8 pad0[0x62];
    s8 x62;
    u8 pad63[4];
    u8 x67;
    union {
        u16 h;
        u8 b[2];
    } layer_textures;
    u8 pad6A[0x22];
    u8 x8C;
} ScreenLayerSettings;

typedef struct Cam {
    u128 x0;
    u8 pad10[0x10];
    u8 x20[1];
} Cam;

extern ScreenLayerSettings screen_layer_settings;
// Initial value from level 00; each level sharing this code holds its own pointer here.
ScreenLayerSettings *active_screen_layer_settings = &screen_layer_settings;
extern s32 screen_overlay_texture_address;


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

/* Draws background layer `layer`, if the record gives it a texture: two passes with different
   blending, one over each of the rectangles built by screen_layer_build. */
void screen_layer_draw(u64 **pp, s32 layer) {
    Col colors[2];
    Rect rects[2];
    s32 pass;

    if (active_screen_layer_settings->layer_textures.b[layer] == 0) {
        return;
    }
    if (screen_layer_build(layer, colors, rects, 1) == 0) {
        return;
    }
    pass = 1;
    if (screen_layer_phases.v[layer] > 0.5f) {
        pass = 0;
    }
    PUT(0x1000000000000007ULL);
    PUT(0xE);
    PUT((u64)(screen_overlay_texture_address >> 13) | 0x40000);
    PUT(0x4D);
    PUT(0);
    PUT(0x19);
    PUT(0);
    PUT(9);
    PUT(texture_cache_get_tex0(active_screen_layer_settings->layer_textures.b[layer], 1));
    PUT(7);
    PUT(0x60);
    PUT(0x15);
    PUT(0x33001);
    PUT(0x48);
    PUT(((u64)colors[pass].c[3] << 32) | 0xA8);
    PUT(0x43);
    PUT(0x2400000000000001ULL);
    PUT(1);
    PUT((u32)((colors[pass].w & 0xFFFFFF) | 0x80000000));
    PUT(0x35C);
    screen_layer_draw_strip(pp, 0, 0, 0x1000, 0xD00, &rects[pass]);
    pass ^= 1;
    PUT(0x1000000000000001ULL);
    PUT(0xE);
    PUT(((u64)colors[pass].c[3] << 32) | 0x68);
    PUT(0x43);
    PUT(0x2400000000000001ULL);
    PUT(1);
    PUT((u32)((colors[pass].w & 0xFFFFFF) | 0x80000000));
    PUT(0x35C);
    screen_layer_draw_strip(pp, 0, 0, 0x1000, 0xD00, &rects[pass]);
    PUT(0x1000000000008001ULL);
    PUT(0xE);
    PUT(0);
    PUT(0x3F);
}
