#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef union {
    s32 i;
    u8 b;
} Chan;

typedef struct {
    u8 pad0[0x228];
    f32 f228;
    f32 f22C;
    u8 pad230[0x238 - 0x230];
    f32 f238;
    f32 f23C;
    u8 pad240[0x250 - 0x240];
    Chan r;
    Chan g;
    Chan b;
} Fog;

typedef struct {
    u8 pad0[7];
    u8 f07;
} Type2;

typedef struct {
    s32 f00[0x24];
    s32 f90[132];
} Type3;

extern Fog view_render_params;
extern u8 D_0022132C;
extern u8 D_0022132D;
extern u8 D_0022132E;
extern f32 D_00221330;
extern f32 D_00221334;
extern f32 D_00221338;
extern f32 D_0022133C;
extern Type2 D_002069D0[];
extern Type3 D_001D2280[];
extern s32 is_online_game;
extern s32 D_002213E0;
extern s32 current_level;
extern s32 D_0022140C;
extern s32 D_0021DAA0;
extern u8 D_0023AD00[];

extern s32 func_004F55C0(void);
extern s32 func_00449B28(s32, s32);
extern void func_00161D00(void);
extern void func_0015ADC8(void);
extern void func_00126E20(s32);
extern void snd_queue_command_50(s32, s32, s32, s32, s32);
extern void func_00159138(void);
extern s32 func_00157FA8(void);
extern void sound_voices_reset(void);
extern void func_00489E20(void);
extern void func_001585A8(s32);
extern void func_00158578(void);
extern void gfx_set_fill_color(s32, s32, s32);
extern void func_00159AE0(s32, void *);
extern s32 sce_gs_sync_v(s32);
extern void memcard_update(void);
extern void func_004653A0(void);
extern s32 func_00463F08(void);
extern s32 func_00159498(s32);
extern void func_004E9020(void);

/* Shuts the current scene down: stops sound, releases the loaded sound banks, resets the fog to
   defaults, fills the screen black and keeps updating until the memory card and streaming states
   are idle, then removes the DMA handlers. Skips all of this when func_004F55C0 returns nonzero. */
void func_004E3548(void) {
    s32 i;

    if (func_004F55C0() == 0) {
        if (D_002213E0 != 0) {
            func_00449B28(5, 0);
        }
        current_level = D_002213E0;
        D_0021DAA0 = 0;
        if (is_online_game == 1) {
            func_00161D00();
            func_0015ADC8();
        }
        func_00126E20(0);
        snd_queue_command_50(2, 0, 0, 0, 0);
        func_00159138();
        func_00157FA8();
        sound_voices_reset();
        func_00489E20();
        D_002069D0[0].f07 = 1;
        for (i = 0; i < 132; i++) {
            if (D_001D2280[0].f90[i]) {
                func_001585A8(D_001D2280[0].f90[i]);
                func_00158578();
                D_0022140C = 0;
                D_001D2280[0].f90[i] = 0;
            }
        }
        view_render_params.b.i = 16;
        view_render_params.r.i = 0;
        view_render_params.g.i = 0;
        view_render_params.f228 = 0.0f;
        view_render_params.f22C = 524288.0f;
        view_render_params.f238 = 255.0f;
        view_render_params.f23C = 128.0f;
        D_0022132C = view_render_params.r.b;
        D_0022132D = view_render_params.g.b;
        D_0022132E = view_render_params.b.b;
        D_00221330 = view_render_params.f228;
        D_00221334 = 524288.0f;
        D_00221338 = 255.0f;
        D_0022133C = 128.0f;
        gfx_set_fill_color(0, 0, 0);
        func_00159AE0(current_level, D_0023AD00);
        D_002069D0[0].f07 = 1;
        do {
            func_00126E20(0);
            sce_gs_sync_v(0);
            memcard_update();
            func_004653A0();
            if (is_online_game == 1) {
                func_00161D00();
                func_0015ADC8();
            }
        } while (func_00463F08() == 0);
        func_00126E20(0);
        sce_gs_sync_v(0);
        memcard_update();
        func_004653A0();
        if (is_online_game == 1) {
            func_00161D00();
            func_0015ADC8();
        }
        while (func_00157FA8() != 0) {
        }
        func_00158578();
        func_00159498(0);
        func_00159498(0);
        D_002069D0[0].f07 = 0;
        func_004E9020();
    }
    if (is_online_game == 1) {
        func_00161D00();
        func_0015ADC8();
    }
}
