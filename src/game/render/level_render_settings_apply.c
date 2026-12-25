/* cflags: @divpad -mvu0-use-vf0-vf2 -G16 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Texture {
    char pad0[12];
    u8 log_width, log_height;
    s16 kind;
} Texture;

typedef struct Point {
    f32 x, y;
} Point;

typedef struct Settings {
    char pad0[0x1C];
    f32 f1C;
    char pad20[0x48];
    u8 textures[2];
    char pad6A[0x86];
    s16 fF0, fF2, fF4, fF6;
    char padF8[8];
    s16 f100;
    s32 f104;
    s32 f108;
    f32 f10C, f110, f114, f118, f11C;
} Settings;

typedef struct Scene {
    char pad0[0x150];
    vu0_q f150;
    char pad160[0x3DA0];
    vu0_q f3F00;
    f32 f3F10, f3F14, f3F18, f3F1C, f3F20, f3F24;
} Scene;

extern Settings D_003DC050;
Settings *level_render_settings = &D_003DC050;
extern Texture D_00237D40[];
extern Scene D_0026B0C0;
extern Point D_00221F88[2];
extern f32 D_00221F98[2];
extern f32 D_00221FA0[2];
extern Point D_00328E90[2][2];
extern Point D_00328EB0[4];
extern vu0_q D_00221F50, D_00221F60;
typedef struct Word {
    s32 value;
} Word;

typedef struct Float {
    f32 value;
} Float;

extern Float D_00221FA8, D_00221FBC;
extern Word D_00221FB4, D_00221FB8, D_00221FC0, D_00221FC4;
extern Word D_00221FCC, D_00221FD0, D_00221FD4, D_00221FD8, D_00221FDC;
extern s32 func_001633D0(void);
extern s32 rand_int(s32, s32);
extern void camera_build_view_matrices(void);
extern void func_0046FD40(void);

static __inline__ f32 random_unit(void) {
    return ((func_001633D0() >> 16) & 0x7FFF) * (1.0f / 32768.0f);
}

/* The four bytes of a color as floats, red in x. */
static __inline__ vu0_q color_quad(s32 color) {
    s32 a = (color >> 24) & 0xFF, b = (color >> 16) & 0xFF, g = (color >> 8) & 0xFF, r = color & 0xFF;
    vu0_q xy = vu0_quad_floats(r, g);
    u64 zw = vu0_pair_floats(b, a);

    return vu0_join(xy, zw);
}

/* Takes the scroll layers, the timers, the fog color and the fog ranges of the level's settings over into the renderer's globals. */
void level_render_settings_apply(void) {
    f32 r;
    s32 i, k, n;

    for (i = 0; i < 2; i++) {
        if (level_render_settings->textures[i] != 0) {
            D_00221F88[i].x = 1 << D_00237D40[level_render_settings->textures[i]].log_width;
            D_00221F88[i].y = 1 << D_00237D40[level_render_settings->textures[i]].log_height;
        } else {
            D_00221F88[i].y = D_00221F88[i].x = 1.0f;
        }
        for (k = 0; k < 2; k++) {
            D_00328E90[i][k].x = random_unit();
            D_00328E90[i][k].y = random_unit();
            r = random_unit();
            D_00221F98[i] = r;
            D_00221FA0[i] = r;
        }
    }
    D_00221FA8.value = random_unit();
    D_00221F60 = D_00221F50;
    D_00221FB8.value = 0;
    D_00221FC0.value = 0;
    D_00221FC4.value = 0;
    for (n = 0; n < 4; n++) {
        D_00328EB0[n].x = 0.0f;
        D_00328EB0[n].y = 0.0f;
    }
    D_00221FB4.value = 0;
    D_00221FBC.value = 1.0f / level_render_settings->f1C;
    D_00221FB8.value = 0;
    D_00221FC4.value = 0;
    if (level_render_settings->fF2 != 0) {
        D_00221FCC.value = rand_int(level_render_settings->fF0, level_render_settings->fF2);
        D_00221FD0.value = rand_int(level_render_settings->fF4, level_render_settings->fF6);
        D_00221FD4.value = rand_int(level_render_settings->fF0, level_render_settings->fF2);
    } else {
        D_00221FCC.value = 0;
        D_00221FD0.value = 0;
        D_00221FD4.value = 0;
    }
    D_00221FD8.value = 0;
    D_00221FDC.value = 0;
    camera_build_view_matrices();
    func_0046FD40();
    D_0026B0C0.f3F18 = level_render_settings->f100;
    D_0026B0C0.f150 = vu0_set_w(D_0026B0C0.f150, vu0_load_w(level_render_settings->f104));
    D_0026B0C0.f3F00 = color_quad(level_render_settings->f108);
    D_0026B0C0.f3F10 = level_render_settings->f10C;
    D_0026B0C0.f3F14 = level_render_settings->f110;
    D_0026B0C0.f3F1C = level_render_settings->f114;
    D_0026B0C0.f3F20 = level_render_settings->f118;
    D_0026B0C0.f3F24 = level_render_settings->f11C;
}
