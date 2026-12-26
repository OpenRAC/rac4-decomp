#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 picture;
    s32 noise;
    u8 show_noise;
    u8 f11;
    u8 pad12[2];
    f32 f14;
    s32 f18;
} SceneScreenState;

typedef struct {
    u8 pad0[0x20];
    s32 f20;
    u8 pad24[8];
    s32 f2C;
    u8 f30;
    u8 f31;
    u8 f32;
} Type2;

extern void scene_screen_run_state_handler(void);
extern void scene_screen_select_stage(void);
extern void scene_screen_update_on_moby(s32, s32, s32, s32, s32, s32, s32);
extern void scene_screen_update_quad(s32, s32, s32, s32);
extern SceneScreenState D_0022FFA0[];
extern Type2 D_003B3A80[];
extern s16 D_001DFCCA[];
s32 D_0021E294 = 0;
s32 scene_screen_alternate_setup = 0;

/* Resets the scene screen settings and applies them: clears the source record, sets up
   D_003B3A80 (differently when `scene_screen_alternate_setup` is set), then updates the screen from the moby or the
   quad source if one is set. */
void scene_screen_reset(void) {
    D_0022FFA0[0].f0 = 0;
    D_0022FFA0[0].f4 = 0;
    D_0022FFA0[0].picture = 0;
    D_0022FFA0[0].noise = 0;
    D_0022FFA0[0].show_noise = 0;
    D_0022FFA0[0].f11 = 0;
    D_0022FFA0[0].f14 = 1.0f;
    D_0022FFA0[0].f18 = 1;
    D_003B3A80[0].f20 = D_0021E294;
    D_003B3A80[0].f2C = 1;
    if (scene_screen_alternate_setup != 0) {
        D_003B3A80[0].f30 = 9;
        D_003B3A80[0].f31 = 1;
        D_003B3A80[0].f32 = 1;
    } else {
        D_003B3A80[0].f30 = 0;
        D_003B3A80[0].f31 = 0;
        D_003B3A80[0].f32 = 0;
    }
    scene_screen_run_state_handler();
    if (D_001DFCCA[0] != 0) {
        scene_screen_select_stage();
    }
    if (D_0022FFA0[0].f0 != 0) {
        scene_screen_update_on_moby(D_0022FFA0[0].f0, D_0022FFA0[0].picture, D_0022FFA0[0].noise, D_0022FFA0[0].show_noise, 0, 1, 0);
    } else if (D_0022FFA0[0].f4 != 0) {
        scene_screen_update_quad(D_0022FFA0[0].f4, D_0022FFA0[0].picture, D_0022FFA0[0].noise, D_0022FFA0[0].show_noise);
    }
}
