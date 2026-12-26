/* cflags: */
/* C from the PAL source src/pal/game/view_load_fog_settings.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x460];
    s32 use_second_fog;
    u8 pad464[0xC];
} Camera;

typedef struct {
    u8 pad0[0x228];
    f32 near_distance;
    f32 far_distance;
    u8 pad230[0x8];
    f32 near_intensity;
    f32 far_intensity;
    u8 pad240[0x10];
    s32 red;
    s32 green;
    s32 blue;
} ViewRenderParams;

extern Camera cameras[];
extern ViewRenderParams view_render_params;
extern u8 D_00220704;
extern u8 D_00220705;
extern u8 D_00220706;
extern f32 D_00220708;
extern f32 D_0022070C;
extern f32 D_00220710;
extern f32 D_00220714;
extern u8 fog_color_red;
extern u8 fog_color_green;
extern u8 fog_color_blue;
extern f32 fog_near_distance;
extern f32 fog_far_distance;
extern f32 fog_near_intensity;
extern f32 fog_far_intensity;
extern s32 D_002214F0;
extern s32 D_00221240;
extern void view_setup_projection(void);

/* Loads the fog colour and ranges from one of two saved sets, picked by the camera's flag at +0x460. */
void view_load_fog_settings(s32 idx)
{
    Camera *c = &cameras[idx];

    if (c->use_second_fog != 0) {
        view_render_params.red = D_00220704;
        view_render_params.green = D_00220705;
        view_render_params.blue = D_00220706;
        view_render_params.near_distance = D_00220708;
        view_render_params.far_distance = D_0022070C;
        view_render_params.near_intensity = D_00220710;
        view_render_params.far_intensity = D_00220714;
        D_002214F0 = 0x40000;
    } else {
        view_render_params.red = fog_color_red;
        view_render_params.green = fog_color_green;
        view_render_params.blue = fog_color_blue;
        view_render_params.near_distance = fog_near_distance;
        view_render_params.far_distance = fog_far_distance;
        view_render_params.near_intensity = fog_near_intensity;
        view_render_params.far_intensity = fog_far_intensity;
        D_002214F0 = 0x7D0000;
    }
    view_setup_projection();
    D_00221240 = 0;
}
