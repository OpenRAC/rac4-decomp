#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 moby_screen;
    s32 quad_screen;
    s32 picture;
    s32 noise;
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
} Type3;

extern SceneScreenRequest D_0022C690[];
extern Type3 scene_screen[];
extern s16 D_001DFC4A[];
extern void scene_screen_update_on_moby(s32, s32, s32, u8, s32, s32, s32);
extern void scene_screen_update_quad(s32, s32, s32, u8);
extern void scene_screen_select_stage(void);
s32 scene_screen_default_corners = 0;
s32 D_0021E274 = 0;

// Resets the request record, sets the pad bytes, then reissues the pending request.
void scene_screen_refresh(void) {
    D_0022C690[0].f14 = 1.0f;
    D_0022C690[0].moby_screen = 0;
    D_0022C690[0].quad_screen = 0;
    D_0022C690[0].picture = 0;
    D_0022C690[0].noise = 0;
    D_0022C690[0].show_noise = 0;
    D_0022C690[0].f11 = 0;
    D_0022C690[0].entry_count = 1;
    scene_screen[0].corners = scene_screen_default_corners;
    scene_screen[0].f2C = 1;
    if (D_0021E274 != 0) {
        scene_screen[0].has_flash = 9;
        scene_screen[0].f31 = 1;
        scene_screen[0].has_glint = 1;
    } else {
        scene_screen[0].has_flash = 0;
        scene_screen[0].f31 = 0;
        scene_screen[0].has_glint = 0;
    }
    if (D_001DFC4A[0] != 0) {
        scene_screen_select_stage();
    }
    if (D_0022C690[0].moby_screen != 0) {
        scene_screen_update_on_moby(D_0022C690[0].moby_screen, D_0022C690[0].picture, D_0022C690[0].noise,
            D_0022C690[0].show_noise, 0, 1, 0);
    } else if (D_0022C690[0].quad_screen != 0) {
        scene_screen_update_quad(D_0022C690[0].quad_screen, D_0022C690[0].picture, D_0022C690[0].noise,
            D_0022C690[0].show_noise);
    }
}
