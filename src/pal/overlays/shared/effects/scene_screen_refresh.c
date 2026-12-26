#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    void *moby_screen;
    void *quad_screen;
    void *picture;
    void *noise;
    u8 show_noise;
    u8 f11;
    u8 pad12[2];
    f32 f14;
    s32 entry_count;
} SceneScreenRequest;

typedef struct {
    u8 pad0[0x20];
    s32 corners;
    u8 pad24[8];
    s32 f2C;
    u8 has_flash;
    u8 f31;
    u8 has_glint;
} Type4;

extern void scene_screen_select_stage(void);
extern void scene_screen_update_on_moby(void *, void *, void *, s32, s32, s32, s32);
extern void scene_screen_update_quad(void *, void *, void *, s32);
extern SceneScreenRequest D_0022C790[];
extern Type4 scene_screen[];
extern s16 D_001DFCCA[];
s32 scene_screen_default_corners = 0;
s32 D_0021E2F4 = 0;

void scene_screen_refresh(void) {
    SceneScreenRequest *s;

    D_0022C790[0].moby_screen = 0;
    D_0022C790[0].quad_screen = 0;
    D_0022C790[0].picture = 0;
    D_0022C790[0].noise = 0;
    D_0022C790[0].show_noise = 0;
    D_0022C790[0].f11 = 0;
    D_0022C790[0].f14 = 1.0f;
    D_0022C790[0].entry_count = 1;
    scene_screen[0].corners = scene_screen_default_corners;
    scene_screen[0].f2C = 1;
    if (D_0021E2F4 != 0) {
        scene_screen[0].has_flash = 9;
        scene_screen[0].f31 = 1;
        scene_screen[0].has_glint = 1;
    } else {
        scene_screen[0].has_flash = 0;
        scene_screen[0].f31 = 0;
        scene_screen[0].has_glint = 0;
    }
    if (D_001DFCCA[0] != 0) {
        scene_screen_select_stage();
    }
    s = D_0022C790;
    if (s->moby_screen != 0) {
        scene_screen_update_on_moby(s->moby_screen, s->picture, s->noise, s->show_noise, 0, 1, 0);
    } else if (s->quad_screen != 0) {
        scene_screen_update_quad(s->quad_screen, s->picture, s->noise, s->show_noise);
    }
}
